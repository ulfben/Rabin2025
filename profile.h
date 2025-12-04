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

struct History final{
	std::string_view name; // Name of the sample
	float average;       // Average time per frame (percentage)
	float min;       // Minimum time per frame (percentage)
	float max;       // Maximum time per frame (percentage)

	History(std::string_view name, float percent) noexcept :
		name(name),
		average(percent),
		min(percent),
		max(percent){}

	void update_values(float percent, float oldRatio, float newRatio) noexcept{
		average = (average * oldRatio) + (percent * newRatio);
		min = (percent < min) ? percent : (min * oldRatio) + (percent * newRatio);
		if(min < 0.0f){
			min = 0.0f;
		}
		max = (percent > max) ? percent : (max * oldRatio) + (percent * newRatio);
	}
};

struct Profile{
	static void Init();
	static void Begin(std::string_view name);
	static void End(std::string_view name);
	static void Draw();

private: 
	static void DumpOutputToBuffer();
	static History StoreInHistory(std::string_view, float percent);	
};
#endif
