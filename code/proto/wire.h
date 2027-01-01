/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>


namespace ProtoWire
{
	using Bytes = std::vector<std::uint8_t>;
	using ByteSpan = std::span<std::uint8_t const>;

	enum class WireType : std::uint8_t {
		VARINT = 0,
		FIXED64 = 1,
		LENGTH = 2,
		GROUP_START = 3, // No longer used in protobuf. We treat groups as an error.
		GROUP_END = 4,
		FIXED32 = 5,
	};

	constexpr std::uint32_t MAX_FIELD_NUMBER = (1u << 29) - 1;
	constexpr std::size_t MAX_VARINT_SIZE = 10;

	std::uint32_t Zigzag32(std::int32_t value);
	std::uint64_t Zigzag64(std::int64_t value);
	std::int32_t Unzigzag32(std::uint32_t value);
	std::int64_t Unzigzag64(std::uint64_t value);

	std::size_t Varint_Size(std::uint64_t value);
	void Put_Varint(Bytes & out, std::uint64_t value);
	void Put_Fixed32(Bytes & out, std::uint32_t value);
	void Put_Fixed64(Bytes & out, std::uint64_t value);

	bool Put_Text_Field(std::span<std::uint8_t> buffer, std::size_t & offset, std::uint32_t field, std::string_view text);

	// As in proto3, a value of 0 or an empty one isn't written. The functions with Present_ in
	// their name always write it.
	class WireWriter
	{
		public:
			explicit WireWriter(Bytes & out);

			void Tag(std::uint32_t field, WireType type);

			void Uint(std::uint32_t field, std::uint64_t value);
			void Int32(std::uint32_t field, std::int32_t value);
			void Int64(std::uint32_t field, std::int64_t value);
			void Sint32(std::uint32_t field, std::int32_t value);
			void Sint64(std::uint32_t field, std::int64_t value);
			void Bool(std::uint32_t field, bool value);
			void Fixed32(std::uint32_t field, std::uint32_t value);
			void Fixed64(std::uint32_t field, std::uint64_t value);
			void Sfixed32(std::uint32_t field, std::int32_t value);
			void Sfixed64(std::uint32_t field, std::int64_t value);
			void Blob(std::uint32_t field, ByteSpan value);
			void String(std::uint32_t field, std::string_view value);

			void Float(std::uint32_t field, float value);
			void Double(std::uint32_t field, double value);

			void Present_Uint(std::uint32_t field, std::uint64_t value);
			void Present_Int32(std::uint32_t field, std::int32_t value);
			void Present_Int64(std::uint32_t field, std::int64_t value);
			void Present_Sint32(std::uint32_t field, std::int32_t value);
			void Present_Sint64(std::uint32_t field, std::int64_t value);
			void Present_Bool(std::uint32_t field, bool value);
			void Present_Fixed32(std::uint32_t field, std::uint32_t value);
			void Present_Fixed64(std::uint32_t field, std::uint64_t value);
			void Present_Sfixed32(std::uint32_t field, std::int32_t value);
			void Present_Sfixed64(std::uint32_t field, std::int64_t value);
			void Present_Float(std::uint32_t field, float value);
			void Present_Double(std::uint32_t field, double value);
			void Present_Blob(std::uint32_t field, ByteSpan value);
			void Present_String(std::uint32_t field, std::string_view value);

			void Packed_Uint32(std::uint32_t field, std::span<std::uint32_t const> values);
			void Packed_Uint64(std::uint32_t field, std::span<std::uint64_t const> values);
			void Packed_Int32(std::uint32_t field, std::span<std::int32_t const> values);
			void Packed_Int64(std::uint32_t field, std::span<std::int64_t const> values);
			void Packed_Sint32(std::uint32_t field, std::span<std::int32_t const> values);
			void Packed_Sint64(std::uint32_t field, std::span<std::int64_t const> values);
			void Packed_Bool(std::uint32_t field, std::span<bool const> values);
			void Packed_Fixed32(std::uint32_t field, std::span<std::uint32_t const> values);
			void Packed_Fixed64(std::uint32_t field, std::span<std::uint64_t const> values);
			void Packed_Sfixed32(std::uint32_t field, std::span<std::int32_t const> values);
			void Packed_Sfixed64(std::uint32_t field, std::span<std::int64_t const> values);
			void Packed_Float(std::uint32_t field, std::span<float const> values);
			void Packed_Double(std::uint32_t field, std::span<double const> values);

			void Message(std::uint32_t field, ByteSpan body);
			void Present_Message(std::uint32_t field, ByteSpan body);

			void Raw(ByteSpan bytes);

		private:
			template<typename T, typename Encode>
			void Packed_Varint(std::uint32_t field, std::span<T const> values, Encode encode);

			template<typename T>
			void Packed_Fixed(std::uint32_t field, std::span<T const> values);

			Bytes & Out;
	};

	enum class WireError : std::uint8_t {
		NONE,
		TRUNCATED,
		VARINT_TOO_LONG,
		BAD_FIELD_NUMBER,
		GROUP,
		BAD_WIRE_TYPE,
	};

	struct WireField {
		std::uint32_t As_Uint32(void) const { return(std::uint32_t(Value)); }
		std::uint64_t As_Uint64(void) const { return(Value); }
		std::int32_t As_Int32(void) const { return(std::int32_t(std::uint32_t(Value))); }
		std::int64_t As_Int64(void) const { return(std::int64_t(Value)); }
		std::int32_t As_Sint32(void) const { return(Unzigzag32(std::uint32_t(Value))); }
		std::int64_t As_Sint64(void) const { return(Unzigzag64(Value)); }
		bool As_Bool(void) const { return(Value != 0); }
		float As_Float(void) const { return(std::bit_cast<float>(std::uint32_t(Value))); }
		double As_Double(void) const { return(std::bit_cast<double>(Value)); }

		std::uint32_t Number = 0;
		WireType Type = WireType::VARINT;
		std::uint64_t Value = 0;
		ByteSpan Body;		// For LENGTH. All other types use Value.
		ByteSpan Encoded;	// The whole field with its number and type.
	};

	class WireReader
	{
		public:
			explicit WireReader(ByteSpan data);

			bool Next(WireField & field);
			WireError Error(void) const { return(Failure); }
			std::size_t Offset(void) const { return(Position); }

		private:
			ByteSpan Data;
			std::size_t Position;
			WireError Failure;
	};

	WireError Read_Varint(ByteSpan data, std::size_t & offset, std::uint64_t & value);

	bool Read_Repeated_Uint32(WireField const & field, std::vector<std::uint32_t> & values);

	bool Read_Repeated_Varint(WireField const & field, std::vector<std::uint64_t> & values);
	bool Read_Repeated_Fixed32(WireField const & field, std::vector<std::uint32_t> & values);
	bool Read_Repeated_Fixed64(WireField const & field, std::vector<std::uint64_t> & values);
}
