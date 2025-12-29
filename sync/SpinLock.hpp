#pragma once
#include "Ilock.hpp"
#include "SpinWait.hpp"
#include <atomic>

using namespace std;

struct SpinLock : ILock {
    atomic_flag f = ATOMIC_FLAG_INIT; //атомарный тип, флаг, изнач опущен

    void lock() override { //метод блокировки
        while (f.test_and_set(memory_order_acquire)) { //барьер памяти
        }
    } //бесконеч цикл (true) пока захватит флаг и не вернет false (выход)
    void unlock() override { f.clear(memory_order_release); } //освобождение замка(false)
    const char* name() const override { return "SpinLock"; }
};
//спинвейт оптимизирован
struct SpinLockSpinWait : ILock {
    atomic_flag f = ATOMIC_FLAG_INIT;

    void lock() override {
        SpinWait sw;
        while (f.test_and_set(memory_order_acquire)) {
            sw.pause(); //разгрузка ресурсов для второго потока на том же ядре
        }
    }
    void unlock() override { f.clear(memory_order_release); }
    const char* name() const override { return "SpinWait (+SpinLock)"; }
};
