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

#include <cstdint>

class EventClass;

namespace Replay
{
	// Increase this if the payload of an event changes. Older replays can't be played then.
	inline constexpr std::uint32_t REPLAY_DATA_VERSION = 1;

	ProtoWire::Bytes Event_Payload(EventClass const & event);
	bool Event_From_Payload(std::uint32_t type, ProtoWire::ByteSpan payload, EventClass & event, ProtoWire::Bytes & variable);
}
