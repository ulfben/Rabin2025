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
//TODO: replace all while->if with std::find_if
//TODO: replace sprintf with std::format
//TODO: invert / extract to reduce function length and scope depth.

struct Sample final{
	unsigned int instances; // # of times ProfileBegin called
	int openProfiles;              // # of times ProfileBegin w/o ProfileEnd
	std::string_view name;               // Name of sample
	float startTime;               // The current open profile start time
	float accumulator;             // All samples this frame added together
	float childrenTime;      // Time taken by all children
	unsigned int parentCount;       // Number of profile parents

	Sample(std::string_view name) noexcept :
		instances(1),
		openProfiles(1),
		name(name),
		startTime(GetExactTime()),
		accumulator(0.0f),
		childrenTime(0.0f),
		parentCount(0){}
};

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

std::vector<Sample> samples{};
std::vector<History> history{};
float profileStartTime = 0.0f;
float profileEndTime = 0.0f;
std::string textBox = "";


void Profile::Init(){
	profileStartTime = GetExactTime();
}

auto find_sample(std::string_view name) noexcept{
	return std::find_if(samples.begin(), samples.end(),
		[&](const Sample& sample){
			return sample.name == name;
		});
}

auto find_measurements(std::string_view name) noexcept{
	return std::find_if(history.begin(), history.end(),
		[&](const History& measure){
			return measure.name == name;
		});
}

void Profile::Begin(std::string_view name){
	auto sample = find_sample(name);
	if(sample == samples.end()){
		samples.emplace_back(name); //create new sample with this name
		return;
	}
	sample->openProfiles++;
	sample->instances++;
	sample->startTime = GetExactTime();
	assert(sample->openProfiles == 1); // max 1 open at once	
}

void Profile::End(std::string_view name){
	unsigned int numParents = 0;
	auto sample = find_sample(name);
	if(sample == samples.end()){
		assert(false && !"ProfileEnd() called without a ProfileBegin()");
		return;
	}
	unsigned int indx = 0;
	int parent = -1;
	float fEndTime = GetExactTime();
	sample->openProfiles--;

	//TODO: extract method to reduce nesting, use algorithm
	// Count all parents and find the immediate parent
	for(auto& inner : samples){
		if(inner.openProfiles >
			0){ // Found a parent (any open profiles are parents)
			numParents++;
			if(parent < 0){ // Replace invalid parent (index)
				parent = indx;
			} else if(inner.startTime >= samples[parent].startTime){ // Replace with more immediate parent
				parent = indx;
			}
		}
		indx++;
	}

	// Remember the current number of parents of the sample
	sample->parentCount = numParents;

	if(parent >= 0){ // Record this time in fChildrenSampleTime (add it in)
		samples[parent].childrenTime +=
			fEndTime - sample->startTime;
	}

	// Save sample time in accumulator
	sample->accumulator += fEndTime - sample->startTime;
}


void Profile::DumpOutputToBuffer(){
	unsigned int i = 0;

	profileEndTime = GetExactTime();

	textBox.clear();

	textBox.append("  Ave :   Min :   Max :   # : Profile Name\n");
	textBox.append("--------------------------------------------\n");

	for(auto& sample : samples){
		unsigned int indent = 0;
		float sampleTime, percentTime, aveTime, minTime, maxTime;
		char line[256], name[256], indentedName[256];
		char ave[16], min[16], max[16], num[16];

		if(sample.openProfiles < 0){
			assert(!"ProfileEnd() called without a ProfileBegin()");
		} else if(sample.openProfiles > 0){
			assert(!"ProfileBegin() called without a ProfileEnd()");
		}

		sampleTime = sample.accumulator - sample.childrenTime;
		percentTime = (sampleTime / (profileEndTime - profileStartTime)) * 100.0f;

		aveTime = minTime = maxTime = percentTime;

		// Add new measurement into the history and get the ave, min, and max
		StoreInHistory(sample.name, percentTime);
		GetFromHistory(sample.name, &aveTime, &minTime, &maxTime);

		// Format the data
		sprintf(ave, "%3.1f", aveTime);
		sprintf(min, "%3.1f", minTime);
		sprintf(max, "%3.1f", maxTime);
		sprintf(num, "%3d", sample.instances);

		strcpy(indentedName, sample.name.data());
		for(indent = 0; indent < sample.parentCount; indent++){
			sprintf(name, "   %s", indentedName);
			strcpy(indentedName, name);
		}

		sprintf(line, "%5s : %5s : %5s : %3s : %s\n", ave, min, max, num,
			indentedName);
		textBox.append(line); // Send the line to text buffer
		i++;
	}
	// Reset samples for next frame
	samples.clear();
	profileStartTime = GetExactTime();
}

void Profile::StoreInHistory(std::string_view name, float percent){	
	float newRatio = 0.8f * GetElapsedTime();
	if(newRatio > 1.0f){
		newRatio = 1.0f;
	}
	float oldRatio = 1.0f - newRatio;

	auto measures = find_measurements(name);
	if(measures == history.end()){
		history.emplace_back(name, percent);
		return;
	}
	measures->update_values(percent, oldRatio, newRatio);
}

void Profile::GetFromHistory(std::string_view name, float* ave, float* min, float* max){
	auto iter = find_measurements(name);
	if(iter == history.end()){
		*ave = *min = *max = 0.0f;
		return;
	}
	*ave = iter->average;
	*min = iter->min;
	*max = iter->max;
}

void Profile::Draw(){
	DumpOutputToBuffer(); // stop the clock and calculate all timings
	if(!textBox.empty()){
		std::cout << textBox << "\n";
	}
}