#define _CRT_SECURE_NO_WARNINGS
#pragma comment(lib, "winmm")
#include "custom_time.h"
#include "profile.h"
#include <chrono>
#include <thread>
using namespace std::literals;

void input(){}
void update(){ std::this_thread::sleep_for(200ms); }
void render(){
    std::this_thread::sleep_for(400ms);

}

int main(){
    bool exitGame = false;
    InitTime();
    ProfileInit();
    while(!exitGame){
        ProfileBegin("Main Game Loop");
        input();
        update();
        ProfileBegin("Graphics");
        render();
        ProfileEnd("Graphics");
        ProfileEnd("Main Game Loop");

        ProfileDumpOutputToBuffer(); // stop the clock and calculate all timings
        ProfileDraw(); // present all measurements for this frame
    }
    return 0;
}