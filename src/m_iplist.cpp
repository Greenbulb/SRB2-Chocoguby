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
/// \file  m_iplist.cpp
/// \brief joined ip list saving/loading

//
// DEFAULTS
//

extern "C"
{
#include "m_iplist.h"
#include "doomtype.h"
#include "console.h"
#include <cstdio>
#include "d_main.h"
}


char joinedIPlist[NUMLOGIP][3][MAX_LOGIP];
char joinedIP[MAX_LOGIP];

// This initializes the above array to have NULL everywhere it should.
void M_InitJoinedIPArray(void)
{
	for (UINT8 index = 0; index < NUMLOGIP; index++)
		joinedIPlist[index][0][0] = joinedIPlist[index][1][0] = joinedIPlist[index][2][0] = '\0';
}

// This adds an entry to the above array
void M_AddToJoinedIPs(char *address, char *date, char *servname)
{
	UINT8 index = 0;
	if ((stricmp(address, "localhost") == 0) || (stricmp(address, "self") == 0))
		return;

	for (index = 0; index < (NUMLOGIP - 1); index++)
	{
		if (strcmp(joinedIPlist[index][0], address) == 0)
			break;
	}

	CONS_Printf("Adding %s (%s) to list of joined servers - %s\n", servname, address, date);

	// Start by moving every IP up 1 slot (dropping the last IP in the table)
	for (; index; index--)
	{
		strlcpy(joinedIPlist[index][0], joinedIPlist[index - 1][0], MAX_LOGIP);
		strlcpy(joinedIPlist[index][1], joinedIPlist[index - 1][1], MAX_LOGIP);
		strlcpy(joinedIPlist[index][2], joinedIPlist[index - 1][2], MAX_LOGIP);
	}

	// and add the new IP at the start of the table!
	strlcpy(joinedIPlist[0][0], address, MAX_LOGIP);
	strlcpy(joinedIPlist[0][1], date, MAX_LOGIP);
	strlcpy(joinedIPlist[0][2], servname, MAX_LOGIP);
	M_SaveJoinedIPs();
}

boolean M_RemoveJoinedIP(UINT8 index)
{
	// Nothing in this slot
	if (!(joinedIPlist[index][0][0] && joinedIPlist[index][1][0]))
	{
		return false;
	}

	joinedIPlist[index][0][0] = joinedIPlist[index][1][0] = '\0';
	M_SaveJoinedIPs();
	return true;
}


void M_SaveJoinedIPs(void)
{
	FILE *file = NULL;
	UINT8 index;
	const char *filepath = va("%s" PATHSEP "%s", srb2home, IPLOGFILE);
	file = fopen(filepath, "w");
	if (!file)
	{
		CONS_Alert(CONS_WARNING, "Could not save recent IP list into %s\n", IPLOGFILE);
		return;
	}

	for (index = 0; index < NUMLOGIP; index++)
	{
		if (*joinedIPlist[index][0])
		{
			fprintf(file, "%s%s%s%s%s\n", joinedIPlist[index][0], IPLOGFILESEP, joinedIPlist[index][1], IPLOGFILESEP, joinedIPlist[index][2]);
		}
	}
	fclose(file);
}

void M_LoadJoinedIPs(void)
{
	FILE *file = NULL;
	UINT8 index = 0;
	char *filepath;
	char *string;
	char buffer[2 * (MAX_LOGIP + 1)];
	filepath = va("%s" PATHSEP "%s", srb2home, IPLOGFILE);
	file = fopen(filepath, "r");
	if (file == NULL)
		return;

	for (index = 0; fgets(buffer, (int)sizeof(buffer), file); index++)
	{
		if (index >= NUMLOGIP)
			break;

		if (!*buffer || (*buffer == '\n'))
			break;

		for (size_t sub = 0; sub < sizeof(buffer); sub++)
		{
			if (buffer[sub] == '\n')
			{
				buffer[sub] = '\0';
				break;
			}
		}

		string = strtok(buffer, IPLOGFILESEP);
		strlcpy(joinedIPlist[index][0], string, MAX_LOGIP);
		string = strtok(NULL, IPLOGFILESEP);
		if (string)
			strlcpy(joinedIPlist[index][1], string, MAX_LOGIP);

		string = strtok(NULL, IPLOGFILESEP);
		if (string)
			strlcpy(joinedIPlist[index][2], string, MAX_LOGIP);
	}
	fclose(file);
}
