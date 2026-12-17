#pragma once
#include "Tracked.h"

#include <chrono>
#include <mutex>
#include <condition_variable>

namespace engine::time
{
    class Timer : public memory::Tracked
    {
    public:
        Timer() = default;
        ~Timer() = default;
        void start();
        void stop();

        void sleepUntil(float ms);

        // returns ms
        float getElapsedTime();
    private:
        std::chrono::steady_clock::time_point startTime;
        std::chrono::steady_clock::time_point endTime;
    };
}