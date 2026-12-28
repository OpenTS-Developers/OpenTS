/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "replay/replaymessages.h"
#include "sha256.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <string_view>
#include <vector>

// Version 1 of the seals. REPLAY-FORMAT.md describes how they are calculated.

namespace Replay
{
	using Digest = SHA256Class::DigestType;

	Digest Seal_Start(std::uint32_t seal_version, std::string_view engine, std::uint32_t data_version,
		ByteSpan launch, ByteSpan init);

	bool Canonical_Frame_Bytes(std::uint32_t frame, Message::Frame const & record, Bytes & out);

	// Add the records in the order of their frames.
	class SealChain
	{
		public:
			explicit SealChain(Digest const & start);
			void Add(std::uint32_t frame, Message::Frame const & record, std::vector<Message::Seal> & closed);
			void Finish(std::uint32_t last_frame, std::vector<Message::Seal> & seals);
			std::uint64_t Intervals_Before(std::uint32_t frame) const;

			// The last frame that the next seal covers.
			std::uint64_t Interval_End(void) const { return(IntervalEnd); }

		private:
			void Close_Interval(std::vector<Message::Seal> & seals);

			SHA256Class Hash;
			std::uint64_t IntervalEnd;	// The last frame of the current interval.
	};

	// Calculates the seals again and compares them with those in the file.
	class SealVerifier
	{
		public:
			explicit SealVerifier(Digest const & start);

			void Add(std::uint32_t frame, Message::Frame const & record);

			void Finish(Message::RecordingSummary const & summary);

			bool Good(void) const { return(!Mismatch.has_value() && !Misplaced.has_value()); }
			std::size_t Compared(void) const { return(Matched); }

			// The frame of the first seal that is wrong.
			std::optional<std::uint32_t> First_Mismatch(void) const { return(Mismatch); }

			// The frame of the first seal that is missing or in the wrong record.
			std::optional<std::uint32_t> First_Misplaced(void) const { return(Misplaced); }

		private:
			void Compare(Message::Seal const & seal);

			SealChain Chain;
			std::map<std::uint32_t, Bytes> Computed;
			std::optional<std::uint32_t> LastFrame;
			std::optional<std::uint32_t> Mismatch;
			std::optional<std::uint32_t> Misplaced;
			std::size_t Matched;
			bool Stopped;
	};
}
