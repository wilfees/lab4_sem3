#pragma once
#include "Ilock.hpp"
#include <mutex>

using namespace std;

struct MutexLock : ILock { //разновидность ILock, в котор реализ его методы
    mutex m; //поле класса мьютекс
    void lock() override { m.lock(); } //реализация метода блокировки (переопределение при наличии метода lock/ошибка)
    void unlock() override { m.unlock(); }
    const char* name() const override { return "Mutexes"; } //метод возврата имени примитива
};
