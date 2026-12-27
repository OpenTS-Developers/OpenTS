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
	ProtoWire::Bytes Event_Payload(EventClass const & event);
	bool Event_From_Payload(std::uint32_t type, ProtoWire::ByteSpan payload, EventClass & event, ProtoWire::Bytes & variable);
}
