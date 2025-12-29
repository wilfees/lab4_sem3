#pragma once
#include "Ilock.hpp"
#include <mutex>
#include <condition_variable>

using namespace std;

struct MonitorLock final : ILock {
    mutex mtx;
    condition_variable cv;
    bool ready = true; //флаг свободно/занято

    void lock() override {
        unique_lock<mutex> lk(mtx);
        cv.wait(lk, [this] { return ready; }); //ожидание ready -> true
        //занимается монитор
        ready = false;
    }

    void unlock() override {
        lock_guard<mutex> lk(mtx);
        ready = true;
        cv.notify_one(); //поднимается ожидающий
    }

    const char* name() const override { return "Monitor"; }
};