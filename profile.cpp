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
	sample->parentCount = numParents;
	if(parent >= 0){ // Record this time in fChildrenSampleTime (add it in)
		samples[parent].childrenTime += fEndTime - sample->startTime;
	}	
	sample->accumulator += fEndTime - sample->startTime;
}

void Profile::DumpOutputToBuffer(){
	profileEndTime = GetExactTime();
	textBox.clear();
	textBox.append("  Ave :   Min :   Max :   # : Profile Name\n");
	textBox.append("--------------------------------------------\n");
	for(auto& sample : samples){				
		if(sample.openProfiles < 0){
			assert(!"ProfileEnd() called without a ProfileBegin()");
		} else if(sample.openProfiles > 0){
			assert(!"ProfileBegin() called without a ProfileEnd()");
		}
		float sampleTime = sample.accumulator - sample.childrenTime;
		float percentTime = (sampleTime / (profileEndTime - profileStartTime)) * 100.0f;					
		auto data = StoreInHistory(sample.name, percentTime);				 
		
		std::string indentedName = std::string(sample.name);
		indentedName.insert(0, 3 * sample.parentCount, ' '); // Indent the name based on parentCount (3 spaces per level)				
		textBox.append(std::format( // Directly format the numbers with width and precision 
			"{:5.1f} : {:5.1f} : {:5.1f} : {:3d} : {}\n", //Equivalent to the old "%5s" around "%3.1f" combo.
			data.average,
			data.minTime,
			data.maxTime,
			sample.instances,
			indentedName
		));
	}	
	samples.clear(); // Reset samples for next frame
	profileStartTime = GetExactTime();
}

History Profile::StoreInHistory(std::string_view name, float percent){	
	float newRatio = 0.8f * GetElapsedTime();
	if(newRatio > 1.0f){
		newRatio = 1.0f;
	}
	float oldRatio = 1.0f - newRatio;

	auto measures = find_measurements(name);
	if(measures == history.end()){
		history.emplace_back(name, percent);
		return history.back();
	}
	measures->update_values(percent, oldRatio, newRatio);
	return *measures;
}

void Profile::Draw(){
	DumpOutputToBuffer(); // stop the clock and calculate all timings
	if(!textBox.empty()){
		std::cout << textBox << "\n";
	}
}