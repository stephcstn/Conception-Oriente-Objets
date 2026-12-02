#pragma once
#include <chrono>

class Chrono {
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
    std::chrono::milliseconds elapsed;
    bool running;

public:
    Chrono();

    void start();
    void stop();
    void reset();

    bool isRunning() const;
    long long getElapsed() const;
};