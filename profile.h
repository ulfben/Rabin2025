/* Copyright (C) Steve Rabin, 2000.
 * All rights reserved worldwide.
 *
 * This software is provided "as is" without express or implied
 * warranties. You may freely copy and compile this source into
 * applications you distribute provided that the copyright text
 * below is included in the resulting source code, for example:
 * "Portions Copyright (C) Steve Rabin, 2000"
 */

#ifndef _PROFILE_H
#define _PROFILE_H

//TODO: maybe #pragma once in addition to the include guards. (minor build perf improvement)
//TODO: const char* -> std::string_view
//TODO: output arguments (GetProfileFromHistory) should be return values
//TODO: which ones can be noexcept? 
//TODO: consider wrapping in a namespace (or struct with static functions, same same)
//TODO: actually - "Profile" arguably *is* the namespace. So replace Profile prefix with Profile namespace. Profile::begin() instead of ProfileBegin()

void ProfileInit(void);
void ProfileBegin(const char* name); 
void ProfileEnd(const char* name);
void ProfileDumpOutputToBuffer(void);
void StoreProfileInHistory(const char* name, float percent);
void GetProfileFromHistory(const char* name, float* ave, float* min, float* max);
void ProfileDraw(void);

#endif
