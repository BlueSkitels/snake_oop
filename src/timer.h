#ifndef __TIMER_H__
#define __TIMER_H__

#include <chrono>

class Timer{
private:
    std::chrono::steady_clock::time_point last_update;
    unsigned int interval;
public:
    Timer(unsigned int interval);

    bool isReady();
    void setInterval(unsigned int interval);
    unsigned int getInterval();
};

#endif