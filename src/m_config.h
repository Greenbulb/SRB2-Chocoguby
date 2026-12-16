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
/// \brief configuration file saving/loading

#include "doomtype.h"

void Command_SaveConfig_f(void);
void Command_LoadConfig_f(void);
void Command_ChangeConfig_f(void);

void M_FirstLoadConfig(void);
// save game config: cvars, aliases..
void M_SaveConfig(const char *filename, boolean forbanpyura);

// the file where game vars and settings are saved
#define CONFIGFILENAME "config.cfg"
// cvars with CV_CLIENT (if they have CV_SAVE) go here
#define BANPCONFIGFILENAME "bnpconfig.cfg"
