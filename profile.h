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
#include <string_view>

//TODO: output arguments (GetProfileFromHistory) should be return values
//TODO: which ones can be noexcept? 

struct Profile{
	static void Init();
	static void Begin(std::string_view name);
	static void End(std::string_view name);
	static void Draw();

private: 
	static void DumpOutputToBuffer();
	static void StoreInHistory(std::string_view, float percent);
	static void GetFromHistory(std::string_view, float* ave, float* min, float* max);
};
#endif
