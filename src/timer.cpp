#include "timer.h"

Timer::Timer(unsigned int interval){
    this->interval = interval;
    this->last_update = std::chrono::steady_clock::now();
}
bool Timer::isReady(){
    auto now = std::chrono::steady_clock::now();

    if(now - last_update >= std::chrono::milliseconds(interval)){
        last_update = now;
        return true;
    }
    return false;
}
void Timer::setInterval(unsigned int interval){
    this->interval = interval;
}
unsigned int Timer::getInterval(){
    return interval;
}