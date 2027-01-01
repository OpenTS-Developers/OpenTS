/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

// Raw deflate data, without a zlib header.
class DeflaterClass
{
	public:
		DeflaterClass(void);
		~DeflaterClass(void);
		DeflaterClass(DeflaterClass const &) = delete;
		DeflaterClass & operator = (DeflaterClass const &) = delete;

		bool Write(std::span<std::uint8_t const> data, std::vector<std::uint8_t> & out);

		bool Sync_Flush(std::vector<std::uint8_t> & out);

		bool Finish(std::vector<std::uint8_t> & out);

	private:
		bool Run(std::span<std::uint8_t const> data, int flush, std::vector<std::uint8_t> & out);

		struct StreamType;
		std::unique_ptr<StreamType> Stream;
		std::vector<std::uint8_t> Buffer;
		bool Failed;
		bool Finished;
};

enum class InflateStatus : std::uint8_t {
	MORE,	// Not at the end yet. Pass more data.
	DONE,
	BROKEN,	// The data is damaged.
	LIMIT,	// The output would be larger than the limit.
	MEMORY,	// Out of memory.
};

class InflaterClass
{
	public:
		explicit InflaterClass(std::uint64_t limit);
		~InflaterClass(void);
		InflaterClass(InflaterClass const &) = delete;
		InflaterClass & operator = (InflaterClass const &) = delete;

		InflateStatus Write(std::span<std::uint8_t const> data, std::vector<std::uint8_t> & out);
		std::uint64_t Total_Out(void) const { return(Total); }

		std::uint64_t Total_In(void) const { return(Used); }

		// The limit must not be lower than Total_Out.
		void Set_Limit(std::uint64_t limit) { Limit = limit; }

	private:
		struct StreamType;
		std::unique_ptr<StreamType> Stream;
		std::vector<std::uint8_t> Buffer;
		// In bytes of output.
		std::uint64_t Limit;
		std::uint64_t Total;
		std::uint64_t Used;
		InflateStatus Status;
};

bool Deflate_All(std::span<std::uint8_t const> data, std::vector<std::uint8_t> & out);

InflateStatus Inflate_All(std::span<std::uint8_t const> data, std::vector<std::uint8_t> & out, std::uint64_t limit);
