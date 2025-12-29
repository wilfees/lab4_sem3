#pragma once
#include "Ilock.hpp"
#include <atomic>

using namespace std;

struct BarrierLock : ILock {
    atomic<bool> flag{false};

    void lock() override {
        while (flag.exchange(true, memory_order_relaxed)) { //крутит пока не захватим true
        }
        //барьер (операции чтения/записи внутри критической секции не начнутся до этой точки)
        atomic_thread_fence(memory_order_acquire);
    }

    void unlock() override {
        //барьер (все изменения данных сделанные внутри секции завершатся до того, как мы снимем флаг.)
        atomic_thread_fence(memory_order_release);

        //сбрас флага
        flag.store(false, memory_order_relaxed);
    }
    const char* name() const override { return "Barrier"; }
};