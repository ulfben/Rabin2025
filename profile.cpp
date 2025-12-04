#include "custom_time.h"
#include "profile.h"
#include <algorithm>
#include <cassert>
#include <format>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <optional>

//forward declarations
// these types and functions are all "private" to this file so no need to put them in the header.
struct Sample;
unsigned count_parents() noexcept;
Sample& closest_parent() noexcept; 
void DumpOutputToBuffer();
History StoreInHistory(std::string_view, float percent);

struct Sample final{
	unsigned int instances;		// # of times ProfileBegin called
	int openProfiles;           // # of times ProfileBegin w/o ProfileEnd
	std::string_view name;      
	float startTime;            
	float accumulator;          // All samples this frame added together
	float childrenTime;			// Time taken by all children
	unsigned int parentCount;   // Number of profile parents

	Sample(std::string_view name) noexcept :
		instances(1),
		openProfiles(1),
		name(name),
		startTime(GetExactTime()),
		accumulator(0.0f),
		childrenTime(0.0f),
		parentCount(0){}

	bool has_parents() const noexcept{
		return parentCount > 0;
	}

	void open() noexcept{
		openProfiles++;
		instances++;
		startTime = GetExactTime();
		assert(openProfiles == 1); // max 1 open at once	
	}

	void close() noexcept{
		float endTime = GetExactTime();
		openProfiles--;
		parentCount = count_parents();
		const float elapsed = endTime - startTime;
		if(has_parents()){
			closest_parent().childrenTime += elapsed;
		}
		accumulator += elapsed;
	}
};

std::vector<Sample> samples{};
std::vector<History> history{};
float profileStartTime = 0.0f;
float profileEndTime = 0.0f;
std::string textBox = "";

std::optional<Sample&> find_sample(std::string_view name) noexcept{
	auto it = std::find_if(samples.begin(), samples.end(),
		[&](const Sample& s){ return s.name == name; });
	if(it == samples.end()){
		return std::nullopt;
	}
	return *it;
}

std::optional<History&> find_measurements(std::string_view name) noexcept{
	auto it = std::find_if(history.begin(), history.end(),
		[&](const History& h){ return h.name == name; });
	if(it == history.end()){
		return std::nullopt;
	}
	return *it;
}

void Profile::Init(){
	profileStartTime = GetExactTime();
}

void Profile::Begin(std::string_view name){
	if(auto sample = find_sample(name)){
		sample->open();        // optional<Sample&> -> Sample&
	} else{
		samples.emplace_back(name);
	}
}

void Profile::End(std::string_view name){
	auto sample = find_sample(name);
	if(!sample){
		assert(false && !"ProfileEnd() called without a ProfileBegin()");
		return;
	}
	sample->close();
}

void Profile::Draw(){
	DumpOutputToBuffer(); // stop the clock and calculate all timings
	if(!textBox.empty()){
		std::cout << textBox << "\n";
	}
}

unsigned count_parents() noexcept{
	return static_cast<unsigned>(
		std::count_if(samples.begin(), samples.end(),
			[](const Sample& inner){ return inner.openProfiles > 0; }) //any open profiles are parents
		);
}

Sample& closest_parent() noexcept{
	Sample* parentSample = nullptr;
	for(auto& inner : samples){
		if(inner.openProfiles < 1){ continue; } // all open profiles are parents	
		if(!parentSample || inner.startTime >= parentSample->startTime){
			parentSample = &inner; // more immediate parent (later startTime)
		}
	}
	assert(parentSample && "No parent found in closest_parent()");
	return *parentSample;
}

void DumpOutputToBuffer(){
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

History StoreInHistory(std::string_view name, float percent){
	float newRatio = 0.8f * GetElapsedTime();
	newRatio = std::min(newRatio, 1.0f);
	float oldRatio = 1.0f - newRatio;
	if(auto m = find_measurements(name)){
		m->update_values(percent, oldRatio, newRatio);
		return *m;
	}
	history.emplace_back(name, percent);
	return history.back();
}