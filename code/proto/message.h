/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "proto/wire.h"

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>


namespace ProtoMessage
{
	// A field that this version doesn't know. We keep it, so that it is still there when the
	// message is written again.
	struct UnknownField {
		std::uint32_t Number = 0;
		ProtoWire::Bytes Encoded; // The whole field with its number and type.
	};

	using UnknownFields = std::vector<UnknownField>;

	struct LimitsType {
		std::size_t String = 1024; // In bytes.
		std::size_t Players = 64;
	};

	struct DecodeContext;

	enum class RuleError : std::uint8_t {
		NONE,
		TOO_LONG,
		TOO_MANY,
		NOT_ASCENDING,
		INVALID,
	};

	struct RuleBreak {
		RuleError Error = RuleError::NONE;
		std::string_view Message;	// The name of its type, such as Player.
		std::uint32_t Field = 0;	// Its number.

		bool operator==(RuleBreak const &) const = default;

		bool operator==(RuleError error) const
		{
			return(Error == error);
		}
	};

	template<typename T>
	ProtoWire::Bytes Encoded(T const & message)
	{
		ProtoWire::Bytes out;
		Encode(message, out);
		return(out);
	}
}
