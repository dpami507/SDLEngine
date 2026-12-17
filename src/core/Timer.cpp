#include "Timer.h"

#include <mutex>
#include <thread>

namespace engine::time
{
    void Timer::start()
    {
        startTime = std::chrono::steady_clock::now();
        endTime = std::chrono::steady_clock::now();
    }
    void Timer::stop()
    {
        endTime = std::chrono::steady_clock::now();
    }

    void Timer::sleepUntil(float ms) {
        auto deadline = startTime + std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<float, std::milli>(ms));

        std::this_thread::sleep_until(deadline);
    }

    // returns ms
    float Timer::getElapsedTime()
    {
        endTime = std::chrono::steady_clock::now();
        auto elapsedTime = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
        return elapsedTime.count() / 1000.0f;
    }
}