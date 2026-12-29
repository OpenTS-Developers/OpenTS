/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include <cstdint>
#include <vector>

class SaveFileClass
{
	public:
		enum ResultType {
			RESULT_OK,
			RESULT_MISSING,
			RESULT_NOT_A_SAVE,
			RESULT_UNSUPPORTED_VERSION,
			RESULT_CORRUPT,
			RESULT_WRITE_FAILED,
			RESULT_NO_MEMORY,
			RESULT_TOO_LARGE,
		};

		enum {
			FORMAT_VERSION = 1,
			HEADER_SIZE = 32,
		};

		SaveFileClass(void);

		void Set_String(int id, char const * text);
		void Set_Int(int id, int value);
		void Set_Time(int id, FILETIME const & time);
		bool Get_String(int id, char * text, int size) const;
		bool Get_Int(int id, int * value) const;
		bool Get_Time(int id, FILETIME * time) const;
		void Clear_Fields(void);

		ResultType Write(char const * path) const;
		ResultType Read(char const * path);
		ResultType Read_Fields(char const * path);

		static char const * Result_Text(ResultType result);
		static std::uint32_t Checksum(unsigned char const * data, std::uint32_t length, std::uint32_t seed = 0);

		std::vector<unsigned char> Content;	// Uncompressed.

	private:
		// The numbers are stored in the files, so don't change them.
		enum FieldKind {
			FIELD_STRING = 1,
			FIELD_INT = 2,
			FIELD_TIME = 3,
		};

		struct FieldType {
			int ID;
			int Kind;
			std::vector<unsigned char> Bytes;
		};

		FieldType const * Find(int id, int kind) const;
		void Set(int id, int kind, void const * data, std::size_t length);
		void Serialize_Fields(std::vector<unsigned char> & table) const;
		ResultType Parse_Fields(unsigned char const * table, std::uint32_t length);

		std::vector<FieldType> Fields;
};
