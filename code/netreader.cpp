/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "netreader.h"


namespace NetPacket
{
	Reader::Reader(std::span<std::byte const> data) noexcept
		: Data(data), Position(0)
	{
	}


	std::size_t Reader::Offset(void) const noexcept
	{
		return(Position);
	}


	std::size_t Reader::Remaining(void) const noexcept
	{
		return(Data.size() - Position);
	}


	bool Reader::Empty(void) const noexcept
	{
		return(Remaining() == 0);
	}


	std::optional<std::span<std::byte const>> Reader::Take(std::size_t size) noexcept
	{
		if (size > Remaining()) {
			return(std::nullopt);
		}

		std::span<std::byte const> bytes = Data.subspan(Position, size);
		Position += size;
		return(bytes);
	}
}
