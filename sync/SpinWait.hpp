#pragma once
#include <thread>

using namespace std;

struct SpinWait {
    int spins = 0;

    void pause() noexcept {
        if (spins < 50) {
            ++spins;
        } else {
            this_thread::yield(); //отдача квант
        }
    }

    void reset() noexcept { spins = 0; }
};
