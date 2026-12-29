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

/* $Header: /CounterStrike/IPXADDR.CPP 1     3/03/97 10:24a Joe_bostic $ */
/***************************************************************************
 **   C O N F I D E N T I A L --- W E S T W O O D    S T U D I O S        **
 ***************************************************************************
 *                                                                         *
 *                 Project Name : Command & Conquer                        *
 *                                                                         *
 *                    File Name : IPXADDR.CPP                              *
 *                                                                         *
 *                   Programmer : Bill Randolph                            *
 *                                                                         *
 *                   Start Date : December 19, 1994                        *
 *                                                                         *
 *                  Last Update : December 19, 1994   [BR]                 *
 *                                                                         *
 *-------------------------------------------------------------------------*
 * Functions:                                                              *
 *   IPXAddressClass::IPXAddressClass -- class constructor                 *
 *   IPXAddressClass::IPXAddressClass -- class constructor form 2          *
 *   IPXAddressClass::IPXAddressClass -- class constructor form 3          *
 *   IPXAddressClass::Set_Address -- sets the IPX address values           *
 *   IPXAddressClass::Set_Address -- sets the IPX values from a header     *
 *   IPXAddressClass::Get_Address -- retrieves the IPX address values      *
 *   IPXAddressClass::Get_Address -- copies address into an IPX header     *
 *   IPXAddressClass::Is_Broadcast -- tells if this is a broadcast address *
 *   IPXAddressClass::operator== -- overloaded comparison operator         *
 *   IPXAddressClass::operator!= -- overloaded comparison operator         *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "ipxaddr.h"

#include <cstdio>
#include <cstring>
#include <winsock.h>


/***************************************************************************
 * IPXAddressClass::IPXAddressClass -- class constructor                   *
 *                                                                         *
 * This default constructor generates a broadcast address.                 *
 *                                                                         *
 * INPUT:                                                                  *
 *      net      Network Number for this address                           *
 *      node      Node Address for this address                            *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   12/19/1994 BR : Created.                                              *
 *=========================================================================*/
IPXAddressClass::IPXAddressClass(void)
{
	IP = INADDR_BROADCAST;
	Port = 0;

}	/* end of IPXAddressClass */


/***************************************************************************
 * IPXAddressClass::IPXAddressClass -- class constructor form 2            *
 *                                                                         *
 * INPUT:                                                                  *
 *      ip       IPv4 address, in network byte order                       *
 *      port     port number, in network byte order                        *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   12/19/1994 BR : Created.                                              *
 *=========================================================================*/
IPXAddressClass::IPXAddressClass(uint32_t ip, uint16_t port)
{
	IP = ip;
	Port = port;

}	/* end of IPXAddressClass */


/***************************************************************************
 * IPXAddressClass::Set_Address -- sets the address values                 *
 *                                                                         *
 * INPUT:                                                                  *
 *      ip       IPv4 address, in network byte order                       *
 *      port     port number, in network byte order                        *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   12/19/1994 BR : Created.                                              *
 *=========================================================================*/
void IPXAddressClass::Set_Address(uint32_t ip, uint16_t port)
{
	IP = ip;
	Port = port;

}	/* end of Set_Address */


/***************************************************************************
 * IPXAddressClass::Is_Broadcast -- tells if this is a broadcast address   *
 *                                                                         *
 * INPUT:                                                                  *
 *      none.                                                              *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   12/19/1994 BR : Created.                                              *
 *=========================================================================*/
int IPXAddressClass::Is_Broadcast(void) const
{
	return(IP == INADDR_BROADCAST);

}	/* end of Is_Broadcast */


bool IPXAddressClass::operator == (IPXAddressClass & addr)
{
	if (IP != addr.IP) {
		return(false);
	}
	// A port of 0 matches every port.
	return(Port == 0 || addr.Port == 0 || Port == addr.Port);
}


bool IPXAddressClass::operator != (IPXAddressClass & addr)
{
	return(!(*this == addr));
}


/// <summary>
/// The next call overwrites the text.
/// </summary>
const char *IPXAddressClass::As_String(void)
{
	static char _addr_str[128];

	const unsigned char *quad = reinterpret_cast<const unsigned char *>(&IP);

	// With a tunnel, a player has only an ID, which is stored as the port.
	if (IP == 0) {
		sprintf(_addr_str, "tunnel id %d", ntohs(Port));
	} else {
		sprintf(_addr_str, "%d.%d.%d.%d:%d", quad[0], quad[1], quad[2], quad[3], ntohs(Port));
	}

	return(_addr_str);
}

/************************** end of ipxaddr.cpp *****************************/
