/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "ipxaddr.h"

#include <cstdint>
#include <cstring>
#include <memory>
#include <vector>


enum class SocketError
{
	NONE,
	WOULD_BLOCK,	// Nothing to receive, or no room to send.
	RESET,
	MESSAGE_SIZE,
	OTHER
};


struct TransferResult
{
	SocketError Error;
	int Length;
};


// In network byte order. Broadcast is 0 if the interface has none.
struct InterfaceType
{
	uint32_t Address;
	uint32_t Broadcast;
};


// Converts a port to network byte order.
inline uint16_t Socket_Network_Port(uint16_t port)
{
	unsigned char const bytes[2] = {
		static_cast<unsigned char>(port >> 8),
		static_cast<unsigned char>(port & 0xff)
	};

	uint16_t network = 0;
	std::memcpy(&network, bytes, sizeof(network));
	return(network);
}


class SocketClass
{
	public:
		virtual ~SocketClass(void) = default;

		virtual bool Open(unsigned short port) = 0;
		virtual void Close(void) = 0;
		virtual bool Is_Open(void) const = 0;

		virtual bool Set_Broadcast(bool enable) = 0;
		virtual bool Set_Buffer_Sizes(int receive, int send) = 0;

		virtual void Clear_Error(void) = 0;

		virtual TransferResult Send_To(void const * buffer, int length, IPXAddressClass const & to) = 0;
		virtual TransferResult Receive_From(void * buffer, int length, IPXAddressClass & from) = 0;

		virtual bool Local_Interfaces(std::vector<InterfaceType> & interfaces) = 0;
};


// For tests. Sends nothing over the network.
class NullSocketClass : public SocketClass
{
	public:
		struct Datagram
		{
			IPXAddressClass Address;
			std::vector<unsigned char> Bytes;
		};

		bool Open(unsigned short port) override;
		void Close(void) override;
		bool Is_Open(void) const override { return(Opened); }

		bool Set_Broadcast(bool enable) override { Broadcast = enable; return(true); }
		bool Set_Buffer_Sizes(int receive, int send) override;
		void Clear_Error(void) override { PendingError = SocketError::NONE; }

		TransferResult Send_To(void const * buffer, int length, IPXAddressClass const & to) override;
		TransferResult Receive_From(void * buffer, int length, IPXAddressClass & from) override;

		bool Local_Interfaces(std::vector<InterfaceType> & interfaces) override;

		void Deliver(IPXAddressClass const & from, void const * bytes, int length);

		std::vector<Datagram> const & Sent(void) const { return(Outbound); }
		void Clear_Sent(void) { Outbound.clear(); }

		void Set_Would_Block(bool block) { WouldBlock = block; }	// Affects only sending.

		void Set_Next_Receive_Error(SocketError error) { PendingError = error; }

		void Set_Interfaces(std::vector<InterfaceType> interfaces) { Interfaces = std::move(interfaces); }

		unsigned short Bound_Port(void) const { return(Port); }

	private:
		std::vector<Datagram> Inbound;
		std::vector<Datagram> Outbound;
		std::vector<InterfaceType> Interfaces;
		std::size_t NextInbound = 0;
		SocketError PendingError = SocketError::NONE;
		unsigned short Port = 0;
		bool Opened = false;
		bool Broadcast = false;
		bool WouldBlock = false;
};


std::unique_ptr<SocketClass> Socket_Create_Platform_Socket(void);
