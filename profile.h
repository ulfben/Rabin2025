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

//TODO: which ones can be noexcept? 

struct History final{
	std::string_view name; // Name of the sample
	float average;       // Average time per frame (percentage)
	float minTime;       // Minimum time per frame (percentage)
	float maxTime;       // Maximum time per frame (percentage)

	History(std::string_view name, float percent) noexcept :
		name(name),
		average(percent),
		minTime(percent),
		maxTime(percent){}

	void update_values(float percent, float oldRatio, float newRatio) noexcept{
		average = (average * oldRatio) + (percent * newRatio);
		minTime = (percent < minTime) ? percent : (minTime * oldRatio) + (percent * newRatio);
		if(minTime < 0.0f){
			minTime = 0.0f;
		}
		maxTime = (percent > maxTime) ? percent : (maxTime * oldRatio) + (percent * newRatio);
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
