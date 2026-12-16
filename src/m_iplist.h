// SONIC ROBO BLAST 2
//-----------------------------------------------------------------------------
// Copyright (C) 1993-1996 by id Software, Inc.
// Copyright (C) 1998-2000 by DooM Legacy Team.
// Copyright (C) 1999-2024 by Sonic Team Junior.
//
// This program is free software distributed under the
// terms of the GNU General Public License, version 2.
// See the 'LICENSE' file for more details.
//-----------------------------------------------------------------------------
/// \file  m_config.h
/// \brief joined ip list saving/loading

#include "doomtype.h"

// The file where we'll save the last IPs we joined
#define IPLOGFILE "savedips.txt"
#define IPLOGFILESEP "\x90"
#define NUMLOGIP 11
#define MAX_LOGIP 255

// Array where we'll store addresses to display for last servers joined
// {address, servame}
extern char joinedIPlist[NUMLOGIP][3][MAX_LOGIP];

// Keep the address we're joining in mind until we've finished joining.
// Since we don't wanna add an IP address we aren't even sure worked out.
extern char joinedIP[MAX_LOGIP];
// Attempting to rejoin a server from the rejoin menu

void M_InitJoinedIPArray(void);
void M_AddToJoinedIPs(char *address, char *date, char *servname);
boolean M_RemoveJoinedIP(UINT8 index);
void M_SaveJoinedIPs(void);
void M_LoadJoinedIPs(void);
