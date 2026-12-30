/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "replay/replayevent.h"

#include "event.h"

#include <cstddef>
#include <cstring>
#include <utility>


namespace {

using FrameInfoType = decltype(std::declval<EventClass>().Data.FrameInfo);
using VariableType = decltype(std::declval<EventClass>().Data.Variable);

using VariableSizeType = decltype(std::declval<VariableType>().Size);


// The same offsets as in network packets.
std::size_t Payload_Offset(std::uint32_t type)
{
	switch (type) {
		case EventClass::RESPONSE_TIME: return(offsetof(FrameInfoType, Delay));
		case EventClass::ADDPLAYER:     return(offsetof(VariableType, Size));
		default:                        return(0);
	}
}

}


namespace Replay
{

/// <summary>
/// Call this before the event is executed, because ADDPLAYER frees its data then.
/// </summary>
ProtoWire::Bytes Event_Payload(EventClass const & event)
{
	ProtoWire::Bytes payload;
	if (event.Type >= EventClass::LAST_EVENT) {
		return(payload);
	}

	if (event.Type == EventClass::ADDPLAYER) {
		std::uint8_t const * variable = static_cast<std::uint8_t const *>(event.Data.Variable.Pointer);
		VariableSizeType const size = variable != nullptr ? event.Data.Variable.Size : 0;
		std::uint8_t const * first = reinterpret_cast<std::uint8_t const *>(&size);
		payload.assign(first, first + sizeof(size));
		if (variable != nullptr) {
			payload.insert(payload.end(), variable, variable + size);
		}
		return(payload);
	}

	std::uint8_t const * data = reinterpret_cast<std::uint8_t const *>(&event.Data) + Payload_Offset(event.Type);
	payload.assign(data, data + EventClass::EventLength[event.Type]);
	return(payload);
}


/// <summary>
/// Returns false if the event can't be decoded. The data of ADDPLAYER goes into variable, and its
/// pointer in event is null.
/// </summary>
bool Event_From_Payload(std::uint32_t type, ProtoWire::ByteSpan payload, EventClass & event, ProtoWire::Bytes & variable)
{
	variable.clear();
	if (type == EventClass::EMPTY || type >= EventClass::LAST_EVENT) {
		return(false);
	}

	std::size_t const length = EventClass::EventLength[type];
	if (payload.size() < length || (type != EventClass::ADDPLAYER && payload.size() != length)) {
		return(false);
	}

	std::memset(static_cast<void *>(&event.Data), 0, sizeof(event.Data));
	event.Type = static_cast<unsigned char>(type);
	if (length != 0) {
		std::memcpy(reinterpret_cast<std::uint8_t *>(&event.Data) + Payload_Offset(type), payload.data(), length);
	}

	if (type == EventClass::ADDPLAYER) {
		if (payload.size() - length != event.Data.Variable.Size) {
			return(false);
		}
		variable.assign(payload.begin() + length, payload.end());
		event.Data.Variable.Pointer = nullptr;
	}
	return(true);
}

}
