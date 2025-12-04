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
    Profile::Init();
    while(!exitGame){
        Profile::Begin("Everything Else");
        std::this_thread::sleep_for(40ms);
        input();
            Profile::Begin("Update");
            update();
            Profile::End("Update");
            Profile::Begin("Graphics");
            render();
            Profile::End("Graphics");
        Profile::End("Everything Else");       
        
        Profile::Draw(); // present all measurements for this frame
    }
    return 0;
}