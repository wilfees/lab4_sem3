#pragma once
#include <vector>
#include <mutex>

struct PhiloSettings {
    int count = 5; //количество философов
    int eat_time_ms = 100; //время еды
    int think_time_ms = 200; //время размышлений
    int duration_sec = 5; //сколько секунд работает симуляция
};

void run_dining_philosophers(PhiloSettings settings);