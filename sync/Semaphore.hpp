#pragma once
#include "Ilock.hpp"
#include <mutex>
#include <condition_variable> // для ожидания (сна)

using namespace std;

struct BinarySemaphoreLock final : ILock {
    mutex m;
    condition_variable cv;
    bool available = true;
    void lock() override {
        unique_lock<mutex> lk(m); //захват мьютекса для безопасности проверки флага
        
        cv.wait(lk, [this]{ return available; }); //ожидание available -> true (false -> поток засысает, освобождает, повтор)
        available = false; //занимаем счетчкик
    }

    void unlock() override {
        {
            lock_guard<mutex> lk(m); //изменение флага
            available = true; //освобождение
        } //авторазблокировка мьютекса
    
        cv.notify_one(); //будить спящий поток если есть
    }

    const char* name() const override { return "Semaphore"; }
};