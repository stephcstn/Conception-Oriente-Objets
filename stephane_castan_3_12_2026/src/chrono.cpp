#include "../includes/chrono.hpp"

Chrono::Chrono()
    : startTime(),
      elapsed(0),
      running(false) {}

void Chrono::start() {
    if (!running) {
        startTime = std::chrono::high_resolution_clock::now();
        running = true;
    }
}

void Chrono::stop() {
    if (running) {
        elapsed += std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::high_resolution_clock::now() - startTime
        );
        running = false;
    }
}

void Chrono::reset() {
    elapsed = std::chrono::milliseconds(0);
    running = false;
}

bool Chrono::isRunning() const {
    return running;
}

long long Chrono::getElapsed() const {
    return elapsed.count();
}