#define _CRT_SECURE_NO_WARNINGS

#include "custom_time.h"
#include "profile.h"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>

//TODO: replace all character arrays with std::string or std::string_view
//TODO: bValid is a smell. An existing object should always be valid. See if we can remove the possiblity of invalid object in the code. 
//TODO: replace std::array with std::vector
//TODO: replace all loops i < NUM_PROFILE_SAMPLES with ranged for
//TODO: replace all while->if with std::find_if
//TODO: replace sprintf with std::format
//TODO: invert / extract to reduce function length and scope depth.
//TODO: rename to remove hungarian notation. 

struct Sample final{	
	unsigned int iProfileInstances; // # of times ProfileBegin called
	int iOpenProfiles;              // # of times ProfileBegin w/o ProfileEnd
	std::string_view szName;               // Name of sample
	float fStartTime;               // The current open profile start time
	float fAccumulator;             // All samples this frame added together
	float fChildrenSampleTime;      // Time taken by all children
	unsigned int iNumParents;       // Number of profile parents
	
	Sample(std::string_view name) noexcept :		
		iProfileInstances(1),
		iOpenProfiles(1),
		szName(name),
		fStartTime(GetExactTime()),
		fAccumulator(0.0f),
		fChildrenSampleTime(0.0f),
		iNumParents(0){}
};

struct History final{	
	std::string_view szName; // Name of the sample
	float fAve;       // Average time per frame (percentage)
	float fMin;       // Minimum time per frame (percentage)
	float fMax;       // Maximum time per frame (percentage)
	
	History(std::string_view name, float percent) noexcept :		
		szName(name),
		fAve(percent),
		fMin(percent),
		fMax(percent){}
};

std::vector<Sample> g_samples{};
std::vector<History> g_history{};

float g_startProfile = 0.0f;
float g_endProfile = 0.0f;
std::string textBox = "";


void Profile::Init(){
	g_startProfile = GetExactTime();
}
void Profile::Begin(std::string_view name){
	//TODO: find_if
	for(auto& sample : g_samples){
		if(sample.szName == name){
		  // Found the sample
			sample.iOpenProfiles++;
			sample.iProfileInstances++;
			sample.fStartTime = GetExactTime();
			assert(sample.iOpenProfiles == 1); // max 1 open at once
			return;
		}
	}
	g_samples.emplace_back(name); //create new sample with this name
}

void Profile::End(std::string_view name){
	unsigned int numParents = 0;
	for(auto& sample : g_samples){ //TODO: find_if
		if(sample.szName != name){
			continue;
		}
		unsigned int indx = 0;
		int parent = -1;
		float fEndTime = GetExactTime();
		sample.iOpenProfiles--;

		//TODO: extract method to reduce nesting, use algorithm
		// Count all parents and find the immediate parent
		for(auto& inner : g_samples){		
			if(inner.iOpenProfiles >
				0){ // Found a parent (any open profiles are parents)
				numParents++;
				if(parent < 0){ // Replace invalid parent (index)
					parent = indx;
				} else if(inner.fStartTime >= g_samples[parent].fStartTime){ // Replace with more immediate parent
					parent = indx;
				}
			}
			indx++;
		}

		// Remember the current number of parents of the sample
		sample.iNumParents = numParents;

		if(parent >= 0){ // Record this time in fChildrenSampleTime (add it in)
			g_samples[parent].fChildrenSampleTime +=
				fEndTime - sample.fStartTime;
		}

		// Save sample time in accumulator
		sample.fAccumulator += fEndTime - sample.fStartTime;
		return;
	}
}
void Profile::DumpOutputToBuffer(){
	unsigned int i = 0;

	g_endProfile = GetExactTime();

	textBox.clear();

	textBox.append("  Ave :   Min :   Max :   # : Profile Name\n");
	textBox.append("--------------------------------------------\n");

	for(auto& sample : g_samples){
		unsigned int indent = 0;
		float sampleTime, percentTime, aveTime, minTime, maxTime;
		char line[256], name[256], indentedName[256];
		char ave[16], min[16], max[16], num[16];

		if(sample.iOpenProfiles < 0){
			assert(!"ProfileEnd() called without a ProfileBegin()");
		} else if(sample.iOpenProfiles > 0){
			assert(!"ProfileBegin() called without a ProfileEnd()");
		}

		sampleTime = sample.fAccumulator - sample.fChildrenSampleTime;
		percentTime = (sampleTime / (g_endProfile - g_startProfile)) * 100.0f;

		aveTime = minTime = maxTime = percentTime;

		// Add new measurement into the history and get the ave, min, and max
		StoreInHistory(sample.szName, percentTime);
		GetFromHistory(sample.szName, &aveTime, &minTime, &maxTime);

		// Format the data
		sprintf(ave, "%3.1f", aveTime);
		sprintf(min, "%3.1f", minTime);
		sprintf(max, "%3.1f", maxTime);
		sprintf(num, "%3d", sample.iProfileInstances);

		strcpy(indentedName, sample.szName.data());
		for(indent = 0; indent < sample.iNumParents; indent++){
			sprintf(name, "   %s", indentedName);
			strcpy(indentedName, name);
		}

		sprintf(line, "%5s : %5s : %5s : %3s : %s\n", ave, min, max, num,
			indentedName);
		textBox.append(line); // Send the line to text buffer
		i++;
	}
	// Reset samples for next frame
	g_samples.clear();
	g_startProfile = GetExactTime();
}

void Profile::StoreInHistory(std::string_view name, float percent){
	unsigned int i = 0;
	float oldRatio;
	float newRatio = 0.8f * GetElapsedTime();
	if(newRatio > 1.0f){
		newRatio = 1.0f;
	}
	oldRatio = 1.0f - newRatio;

	for(auto& history : g_history){
		if(history.szName != name){ //TODO: find_if
			continue;
		}
		// Found the sample
		history.fAve = (history.fAve * oldRatio) + (percent * newRatio);
		if(percent < history.fMin){
			history.fMin = percent;
		} else{
			history.fMin =
				(history.fMin * oldRatio) + (percent * newRatio);
		}

		if(history.fMin < 0.0f){
			history.fMin = 0.0f;
		}

		if(percent > history.fMax){
			history.fMax = percent;
		} else{
			history.fMax =
				(history.fMax * oldRatio) + (percent * newRatio);
		}
		return;
	}
	g_history.emplace_back(name, percent);
}
void Profile::GetFromHistory(std::string_view name, float* ave, float* min,float* max){	
	auto iter = std::find_if(g_history.begin(), g_history.end(),
		[&](const History& history) {
			return history.szName == name;
		});

	if(iter == g_history.end()){
		*ave = *min = *max = 0.0f;
		return;
	}		
	*ave = iter->fAve;
	*min = iter->fMin;
	*max = iter->fMax;
}

void Profile::Draw(){
	DumpOutputToBuffer(); // stop the clock and calculate all timings
	if(!textBox.empty()){
		std::cout << textBox << "\n";
	}
}