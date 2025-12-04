/* Copyright (C) Steve Rabin, 2000.
 * All rights reserved worldwide.
 *
 * This software is provided "as is" without express or implied
 * warranties. You may freely copy and compile this source into
 * applications you distribute provided that the copyright text
 * below is included in the resulting source code, for example:
 * "Portions Copyright (C) Steve Rabin, 2000"
 */
#pragma once
#ifndef _PROFILE_H
#define _PROFILE_H

//- TODO: maybe #pragma once in addition to the include guards. (minor build perf improvement)
//TODO: const char* -> std::string_view
//TODO: output arguments (GetProfileFromHistory) should be return values
//TODO: which ones can be noexcept? 
//- TODO: consider wrapping in a namespace (or struct with static functions, same same)
//- TODO: separate the public and private interface

struct Profile{
	static void Init();
	static void Begin(const char* name);
	static void End(const char* name);
	static void Draw();

private: 
	static void DumpOutputToBuffer();
	static void StoreInHistory(const char* name, float percent);
	static void GetFromHistory(const char* name, float* ave, float* min, float* max);
};
#endif
