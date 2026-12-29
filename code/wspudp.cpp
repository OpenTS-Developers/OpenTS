/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                     $Archive:: /Sun/WSPUDP.cpp                                             $*
 *                                                                                             *
 *                      $Author:: Joe_b                                                       $*
 *                                                                                             *
 *                     $Modtime:: 8/05/97 6:45p                                               $*
 *                                                                                             *
 *                    $Revision:: 3                                                           $*
 *                                                                                             *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 *                                                                                             *
 *  WSProto.CPP WinsockInterfaceClass to provide an interface to Winsock protocols             *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 *                                                                                             *
 * Functions:                                                                                  *
 * UDPInterfaceClass::UDPInterfaceClass -- Class constructor.                                  *
 * UDPInterfaceClass::Set_Broadcast_Address -- Sets the address to send broadcast packets to   *
 * UDPInterfaceClass::Open_Socket -- Opens a socket for communications via the UDP protocol    *
 * TMC::Message_Handler -- Message handler function for Winsock related messages               *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "wspudp.h"

#include "dbgprint.h"
#include "netadmit.h"
#include "vector.h"

#include <cstdio>
#include <cstring>


extern int WestwoodOnline_PortNumber;

/***********************************************************************************************
 * UDPInterfaceClass::UDPInterfaceClass -- Class constructor.                                  *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    Nothing                                                                           *
 *                                                                                             *
 * OUTPUT:   Nothing                                                                           *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    8/5/97 12:11PM ST : Created                                                              *
 *=============================================================================================*/
UDPInterfaceClass::UDPInterfaceClass (void) :
	BASECLASS(),
	LocalPort(0),
	DestinationPort(0),
	LocalPortSet(false),
	DestinationPortSet(false),
	UseBroadcast(false),
	TunnelID(0),
	TunnelIP(0),
	TunnelPort(0)
{}


/// <summary>
/// Call this before Open_Socket. 0 uses any free port.
/// </summary>
void UDPInterfaceClass::Set_Local_Port(unsigned short port)
{
	LocalPort = port;
	LocalPortSet = true;
}


void UDPInterfaceClass::Set_Destination_Port(unsigned short port)
{
	DestinationPort = port;
	DestinationPortSet = true;
}


void UDPInterfaceClass::Enable_Broadcast(bool enable)
{
	UseBroadcast = enable;
}


/// <summary>
/// With a tunnel, the port of every address is the ID of a player, and its IP is 0.
/// </summary>
/// <param name="local_id">In network byte order, like the port.</param>
/// <param name="tunnel_port">0 for no tunnel.</param>
void UDPInterfaceClass::Configure_Tunnel(unsigned short local_id, unsigned long tunnel_ip, unsigned short tunnel_port)
{
	TunnelID = local_id;
	TunnelIP = tunnel_ip;
	TunnelPort = tunnel_port;
}


TransferResult UDPInterfaceClass::Send_To(void const * buffer, int length, IPXAddressClass const & to)
{
	if (Socket == nullptr) return(TransferResult{SocketError::OTHER, 0});

	if (TunnelPort == 0) {
		return(Socket->Send_To(buffer, length, to));
	}

	char tunnelled[TUNNEL_HEADER_SIZE + WS_RECEIVE_BUFFER_LEN];
	if (length > (int)sizeof(tunnelled) - TUNNEL_HEADER_SIZE) {
		return(TransferResult{SocketError::MESSAGE_SIZE, 0});
	}

	// The tunnel server needs the IDs of the sender and the receiver.
	unsigned short header[] = { TunnelID, to.Get_Port() };
	std::memcpy(tunnelled, header, sizeof(header));
	std::memcpy(tunnelled + TUNNEL_HEADER_SIZE, buffer, length);

	IPXAddressClass const server(TunnelIP, TunnelPort);
	TransferResult result = Socket->Send_To(tunnelled, length + TUNNEL_HEADER_SIZE, server);

	if (result.Error == SocketError::NONE && result.Length > 0) {
		result.Length -= TUNNEL_HEADER_SIZE;
	}

	return(result);
}


TransferResult UDPInterfaceClass::Receive_From(void * buffer, int length, IPXAddressClass & from)
{
	if (Socket == nullptr) return(TransferResult{SocketError::OTHER, 0});

	if (TunnelPort == 0) {
		return(Socket->Receive_From(buffer, length, from));
	}

	char tunnelled[TUNNEL_HEADER_SIZE + WS_RECEIVE_BUFFER_LEN];
	TransferResult const result = Socket->Receive_From(tunnelled, sizeof(tunnelled), from);

	if (result.Error != SocketError::NONE) return(result);

	int rc = result.Length;

	unsigned short header[2];
	// A length of 0 means that the packet is ignored.
	if (rc <= TUNNEL_HEADER_SIZE) return(TransferResult{SocketError::NONE, 0});
	std::memcpy(header, tunnelled, sizeof(header));

	if (header[1] != TunnelID) return(TransferResult{SocketError::NONE, 0});

	rc -= TUNNEL_HEADER_SIZE;
	if (rc > length) return(TransferResult{SocketError::NONE, 0});

	std::memcpy(buffer, tunnelled + TUNNEL_HEADER_SIZE, rc);

	from.Set_Address(0, header[0]);

	return(TransferResult{SocketError::NONE, rc});
}



/***********************************************************************************************
 * UDPIC::~UDPInterfaceClass -- UDPInterface class destructor                                  *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    Nothing                                                                           *
 *                                                                                             *
 * OUTPUT:   Nothing                                                                           *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    10/9/97 12:17PM ST : Created                                                             *
 *=============================================================================================*/
UDPInterfaceClass::~UDPInterfaceClass (void)
{
	Clear_Broadcast_Addresses();

	while ( LocalAddresses.Count() ) {
		delete LocalAddresses[0];
		LocalAddresses.Delete_Index(0);
	}

	Close();
}


void UDPInterfaceClass::Clear_Broadcast_Addresses(void)
{
	while ( BroadcastAddresses.Count() ) {
		delete BroadcastAddresses[0];
		BroadcastAddresses.Delete_Index(0);
	}
}


/***********************************************************************************************
 * UDPInterfaceClass::Set_Broadcast_Address -- Sets the address to send broadcast packets to   *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    Address to add to the broadcast list                                              *
 *                                                                                             *
 * OUTPUT:   Nothing                                                                           *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    8/5/97 12:12PM ST : Created                                                              *
 *=============================================================================================*/
void UDPInterfaceClass::Set_Broadcast_Address (const IPXAddressClass &address)
{
	BroadcastAddresses.Add (new IPXAddressClass(address));
}


/***********************************************************************************************
 * UDPInterfaceClass::Open_Socket -- Opens a socket for communications via the UDP protocol    *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    Socket number to use. Not required for this protocol.                             *
 *                                                                                             *
 * OUTPUT:   True if socket was opened OK                                                      *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    8/5/97 12:13PM ST : Created                                                              *
 *=============================================================================================*/
bool UDPInterfaceClass::Open_Socket(void)
{
	/*
	**	If Winsock is not initialised then do it now.
	*/
	if ( !WinsockInitialised ) {
		if ( !Init()) return( false );
	}

	DebugString("About to open a UDP socket\n");

	/*
	**	Create our UDP socket and bind it to our UDP port number
	*/
	unsigned short const port = LocalPortSet ? LocalPort : (unsigned short) WestwoodOnline_PortNumber;

	if (!Socket->Open(port)) {
		return(false);
	}

	if ( UseBroadcast ) {
		Socket->Set_Broadcast(true);
	}

	/*
	**	Clear out any old local addresses from the local address list.
	*/
	while ( LocalAddresses.Count() ) {
		delete LocalAddresses[0];
		LocalAddresses.Delete_Index(0);
	}

	Register_Local_Addresses();

	/*
	**	Set options for the UDP socket
	*/
	BASECLASS::Set_Socket_Options();

	DebugString("UDP Socket init complete\n");

	return(true);
}


void UDPInterfaceClass::Register_Local_Addresses()
{
	std::vector<InterfaceType> interfaces;

	if (Socket != nullptr && Socket->Local_Interfaces(interfaces)) {

		for (InterfaceType const & found : interfaces) {

			unsigned char * local = new unsigned char[4];
			*reinterpret_cast<uint32_t *>(local) = found.Address;
			LocalAddresses.Add(local);

			if (!UseBroadcast || found.Broadcast == 0) continue;

			IPXAddressClass * broadcast = new IPXAddressClass(found.Broadcast, 0);
			BroadcastAddresses.Add(broadcast);

			DebugString("Added broadcast address: %s\n", broadcast->As_String());
		}
	}

	// IPXAddressClass is a broadcast address by default.
	if (UseBroadcast && BroadcastAddresses.Count() == 0) {
		BroadcastAddresses.Add(new IPXAddressClass());
	}
}


/***********************************************************************************************
 * UDPIC::Broadcast -- Send data via the Winsock socket                                        *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    ptr to buffer containing data to send                                             *
 *           length of data to send                                                            *
 *                                                                                             *
 * OUTPUT:   Nothing                                                                           *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    3/20/96 3:00PM ST : Created                                                              *
 *=============================================================================================*/
void UDPInterfaceClass::Broadcast (void *buffer, int buffer_len)
{
	if (buffer == NULL || buffer_len <= 0 || buffer_len > WS_INTERNET_BUFFER_LEN) {
		Record_Packet_Drop(WS_DROP_SEND_LENGTH);
		return;
	}

	for ( int i=0 ; i<BroadcastAddresses.Count() ; i++ ) {

		/*
		**	Create a temporary holding area for the packet.
		*/
		WinsockBufferType *packet = (WinsockBufferType *)Get_New_Out_Buffer();
		if (packet == NULL) {
			return;
		}

		/*
		**	Copy the packet into the holding buffer.
		*/
		memcpy ( packet->Buffer, buffer, buffer_len );
		packet->BufferLen = buffer_len;

		/*
		**	Indicate that this packet should be broadcast.
		*/
		packet->IsBroadcast = true;

		/*
		**	Set up the send address for this packet.
		*/
		memset (packet->Address, 0, sizeof (packet->Address));
		memcpy (packet->Address, BroadcastAddresses[i], sizeof (IPXAddressClass));

		Build_Packet_CRC(packet);

		/*
		**	Add it to our out list.
		*/
		OutBuffers.Add ( packet );

		Send_Pending();
	}
}


void UDPInterfaceClass::Receive_Pending(void)
{
	// Read a limited number of packets per call, so that a flood of them can't block the game.
	for (int taken = 0; taken < WS_MAX_STATIC_BUFFERS; taken++) {
		IPXAddressClass source;

		TransferResult const received = Receive_From(ReceiveBuffer, sizeof (ReceiveBuffer), source);

		if (received.Error != SocketError::NONE) {
			if (received.Error == SocketError::WOULD_BLOCK) return;
			Clear_Error();
			continue;
		}

		if (received.Length == 0) continue;

		int const rc = received.Length;

		std::span<std::byte const> const datagram(reinterpret_cast<std::byte const *>(ReceiveBuffer), static_cast<std::size_t>(rc));
		NetAdmission::DatagramResult const admission = NetAdmission::Admit_Datagram(datagram, WS_INTERNET_BUFFER_LEN);
		if (!admission.Succeeded()) {
			switch (admission.ErrorCode) {
				case NetAdmission::Error::DATAGRAM_TOO_LARGE:
					Record_Packet_Drop(WS_DROP_RECEIVE_TOO_LARGE);
					break;
				case NetAdmission::Error::BAD_CRC:
					Record_Packet_Drop(WS_DROP_BAD_CRC);
					break;
				default:
					Record_Packet_Drop(WS_DROP_RECEIVE_TOO_SHORT);
					break;
			}
			continue;
		}

		/*
		**	Make sure this packet didn't come from us. If it did then throw it away.
		*/
		bool ours = false;
		uint32_t const from_ip = source.Get_IP();
		for ( int i=0 ; i<LocalAddresses.Count() ; i++ ) {
			if ( ! memcmp (LocalAddresses[i], &from_ip, 4) ) {
				ours = true;
				break;
			}
		}
		if (ours) continue;

		/*
		**	Create a new buffer and store this packet in it.
		*/
		WinsockBufferType * packet = (WinsockBufferType *)Get_New_In_Buffer();
		if (packet == NULL) {
			return;
		}
		packet->BufferLen = static_cast<int>(admission.Payload.size());
		packet->CRC = admission.WireCRC;
		memcpy(packet->Buffer, admission.Payload.data(), admission.Payload.size());

		/*
		**	Copy the address data into the holding buffer address area.
		*/
		memset ( packet->Address, 0, sizeof (packet->Address) );
		memcpy ( packet->Address, &source, sizeof (source) );

		/*
		**	Add the holding buffer to the packet list.
		*/
		InBuffers.Add (packet);
	}
}


void UDPInterfaceClass::Send_Pending(void)
{
	while (OutBuffers.Count() > 0) {
		WinsockBufferType * packet = OutBuffers[0];

		/*
		**	Set up the address structure of the outgoing packet
		*/
		IPXAddressClass destination;
		memcpy (&destination, packet->Address, sizeof (destination));

		if (destination.Get_Port() == 0) {
			unsigned short const port = DestinationPortSet ? DestinationPort : (unsigned short)WestwoodOnline_PortNumber;
			destination.Set_Port(Socket_Network_Port(port));
		}

		// The CRC is stored directly before Buffer and sent with it.
		TransferResult const sent = Send_To ( ((char const *)packet->Buffer) - sizeof(packet->CRC), packet->BufferLen + sizeof(packet->CRC), destination );

		if (sent.Error != SocketError::NONE) {
			if (sent.Error != SocketError::WOULD_BLOCK) {
				Clear_Error();
			}
			break;
		}

		OutBuffers.Delete_Index(0);
		if (packet->IsAllocated) {
			delete packet;
		} else {
			packet->InUse = false;
			OutBuffersUsed--;
		}
	}
}
