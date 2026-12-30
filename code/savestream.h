/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "abstract.h"
#include "loco.h"
#include "swizzle.h"
#include "win.h"

#include <array>
#include <cstddef>
#include <deque>
#include <new>
#include <optional>
#include <source_location>
#include <string>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>

class SaveStreamClass;

template<typename T>
concept SwizzleTarget = std::is_base_of_v<AbstractClass, std::remove_cv_t<T>>
	|| std::is_base_of_v<LocomotionClass, std::remove_cv_t<T>>;

template<typename T>
concept HasSerializeMember = requires(T & object, SaveStreamClass & stream) {
	object.Serialize(stream);
};

template<typename T>
concept HasSerializeMemberWhere = requires(T & object, SaveStreamClass & stream, std::source_location const & where) {
	object.Serialize(stream, where);
};


// Serialize both saves and loads. Give it the pointer variable itself, not a copy, because its
// address is filled in after loading. A union can only be saved in one piece if it contains no
// pointers.
class SaveStreamClass
{
	public:
		enum ModeType {
			MODE_SAVE,
			MODE_LOAD
		};

		SaveStreamClass(std::vector<unsigned char> & buffer, ModeType mode);

		bool Is_Saving(void) const {return(Mode == MODE_SAVE);}
		bool Is_Loading(void) const {return(Mode == MODE_LOAD);}

		bool Was_Error(void) const {return(Failed);}

		void Fail(void);

		unsigned int Version(void) const {return(FormatVersion);}

		// Only used in reports about pointers that couldn't be resolved.
		void Set_Context(char const * ownertype, SwizzleIDType ownerid = 0)
		{
			OwnerType = ownertype;
			OwnerID = ownerid;
		}
		char const * Context_Type(void) const {return(OwnerType);}
		SwizzleIDType Context_ID(void) const {return(OwnerID);}

		unsigned int Offset(void) const {return(Cursor);}

		// Until the scope ends, reading past end fails.
		class BoundScope
		{
			public:
				BoundScope(SaveStreamClass & stream, unsigned int end)
					: Stream(stream), Previous(stream.Limit)
				{
					if (end <= Stream.Limit) {
						Stream.Limit = end;
					}
				}

				~BoundScope(void) {Stream.Limit = Previous;}

				BoundScope(BoundScope const &) = delete;
				BoundScope & operator=(BoundScope const &) = delete;

			private:
				SaveStreamClass & Stream;
				unsigned int Previous;
		};
		unsigned int Size(void) const {return((unsigned int)Buffer->size());}
		void Overwrite_Bytes(unsigned int offset, void const * data, int length);

		void Serialize_Bytes(void * data, int length);

		// Check a count from the file with this before you allocate memory. each is the smallest
		// size of an element in bytes.
		bool Fits(int count, std::size_t each)
		{
			if (Is_Loading()) {
				std::size_t const room = (std::size_t)(Limit - Cursor) / (each > 0 ? each : 1);
				if (count < 0 || (std::size_t)count > room) {
					Fail();
					return(false);
				}
			}
			return(true);
		}

		template<typename C>
		bool Reserve(C & container, int count)
		{
			if (count < 0 || (std::size_t)count > container.max_size()) {
				Fail();
				return(false);
			}

			try {
				container.clear();
				container.resize((std::size_t)count);
			} catch (std::bad_alloc const &) {
				container.clear();
				Fail();
				return(false);
			}
			return(true);
		}

		template<typename T> requires (std::is_arithmetic_v<T> || std::is_enum_v<T>)
		void Serialize(T & value)
		{
			Serialize_Bytes(&value, sizeof(value));
		}

		// Pointers are saved as IDs. After loading, they are only valid once Swizzler.Resolve has
		// run.
		template<SwizzleTarget T>
		void Serialize(T * & pointer, std::source_location const & where = std::source_location::current())
		{
			SwizzleIDType id = Is_Loading() ? 0 : Swizzler.ID_Of(pointer);
			Serialize_Bytes(&id, sizeof(id));

			if (Is_Loading() && !Was_Error()) {
				Swizzler.Swizzle((void **)&pointer, id, OwnerType, OwnerID, typeid(T).name(), where.file_name(), where.line());
			}
		}

		template<typename T> requires (HasSerializeMember<T> && !HasSerializeMemberWhere<T>)
		void Serialize(T & object)
		{
			object.Serialize(*this);
		}

		template<typename T> requires HasSerializeMemberWhere<T>
		void Serialize(T & object, std::source_location const & where = std::source_location::current())
		{
			object.Serialize(*this, where);
		}

		template<typename T, int N>
		void Serialize(T (&array)[N], std::source_location const & where = std::source_location::current())
		{
			if constexpr (std::is_arithmetic_v<T> || std::is_enum_v<T>) {
				Serialize_Bytes(array, sizeof(array));
			} else {
				for (int index = 0; index < N; index++) {
					Serialize_Element(array[index], where);
				}
			}
		}

		// Only for text. Everything after the first zero is lost.
		template<int N>
		void Serialize(char (&value)[N], std::source_location const & = std::source_location::current())
		{
			int count = 0;

			if (Is_Saving()) {
				while (count < N - 1 && value[count] != '\0') {
					count++;
				}
			}

			Serialize(count);

			if (Is_Loading() && (count < 0 || count >= N)) {
				Fail();
				return;
			}

			if (count > 0) {
				Serialize_Bytes(value, count);
			}

			if (Is_Loading()) {
				for (int index = count; index < N; index++) {
					value[index] = '\0';
				}
			}
		}

		template<typename T, std::size_t N>
		void Serialize(std::array<T, N> & value, std::source_location const & where = std::source_location::current())
		{
			if constexpr (std::is_arithmetic_v<T> || std::is_enum_v<T>) {
				if constexpr (N > 0) {
					Serialize_Bytes(value.data(), (int)(sizeof(T) * N));
				}
			} else {
				for (std::size_t index = 0; index < N; index++) {
					Serialize_Element(value[index], where);
				}
			}
		}

		template<typename T> requires (!std::is_same_v<T, bool>)
		void Serialize(std::vector<T> & value, std::source_location const & where = std::source_location::current())
		{
			int count = (int)value.size();
			Serialize(count);

			if (Is_Loading()) {
				if (!Fits(count, (std::is_arithmetic_v<T> || std::is_enum_v<T>) ? sizeof(T) : 1)) {
					return;
				}
				if (!Reserve(value, count)) {
					return;
				}
			}

			if constexpr (std::is_arithmetic_v<T> || std::is_enum_v<T>) {
				if (count > 0) {
					Serialize_Bytes(value.data(), (int)(sizeof(T) * count));
				}
			} else {
				for (int index = 0; index < count; index++) {
					Serialize_Element(value[index], where);
				}
			}
		}

		template<typename T>
		void Serialize(std::optional<T> & value, std::source_location const & where = std::source_location::current())
		{
			bool present = value.has_value();
			Serialize(present);

			if (Is_Loading()) {
				value.reset();
				if (present) {
					value.emplace();
				}
			}

			if (present) {
				Serialize_Element(*value, where);
			}
		}

		template<typename T>
		void Serialize(std::deque<T> & value, std::source_location const & where = std::source_location::current())
		{
			int count = (int)value.size();
			Serialize(count);

			if (Is_Loading()) {
				if (!Fits(count, 1)) {
					return;
				}
				if (!Reserve(value, count)) {
					return;
				}
			}

			for (int index = 0; index < count; index++) {
				Serialize_Element(value[index], where);
			}
		}

		void Serialize(std::vector<bool> & value)
		{
			int count = (int)value.size();
			Serialize(count);

			if (Is_Loading()) {
				if (!Fits(count, 1) || !Reserve(value, count)) {
					return;
				}
			}

			for (int index = 0; index < count; index++) {
				bool element = value[(std::size_t)index];
				Serialize(element);
				value[(std::size_t)index] = element;
			}
		}

		void Serialize(std::string & value)
		{
			int count = (int)value.size();
			Serialize(count);

			if (Is_Loading()) {
				if (!Fits(count, 1) || !Reserve(value, count)) {
					return;
				}
			}

			if (count > 0) {
				Serialize_Bytes(value.data(), count);
			}
		}

		template<typename A, typename B>
		void Serialize(std::pair<A, B> & value, std::source_location const & where = std::source_location::current())
		{
			Serialize_Element(value.first, where);
			Serialize_Element(value.second, where);
		}

	private:
		template<typename T>
		void Serialize_Element(T & element, std::source_location const & where)
		{
			if constexpr (requires { Serialize(element, where); }) {
				Serialize(element, where);
			} else {
				Serialize(element);
			}
		}

		std::vector<unsigned char> * Buffer;
		unsigned int Cursor;

		unsigned int Limit;
		ModeType Mode;
		bool Failed;
		unsigned int FormatVersion;

		char const * OwnerType;
		SwizzleIDType OwnerID;
};


// For bit fields, which can't be passed by reference.
#define SERIALIZE_BIT(stream, field) \
	do { \
		bool serialize_bit = ((field) != 0); \
		(stream).Serialize(serialize_bit); \
		(field) = serialize_bit; \
	} while (false)


extern unsigned int LoadedSaveVersion;
