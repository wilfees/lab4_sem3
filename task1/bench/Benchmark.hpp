#pragma once
#include "../../sync/Ilock.hpp"
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <string>
#include <thread>
#include <vector>

using namespace std;

struct Result { 
    string name;
    long long mcs = 0;
    double ops_per_sec = 0.0;
    bool ok = false;
};

//реализация барьера
struct SimpleBarrier {
    mutex m;
    condition_variable cv; //хранилище потоков
    size_t threshold; //порог потоков
    size_t count;
    size_t generation;

    explicit SimpleBarrier(size_t n) : threshold(n), count(n), generation(0) {} //конструктор кол-ва потоков,поколения, счетчик с 0

    void arrive_and_wait() { //вызов каждого потока на старте
        unique_lock<mutex> lk(m);
        //захват мьютекса, вход в крит саекцию, изменение count одним потоком
        size_t gen = generation; 
        if (--count == 0) { //уменьшение потоков на 1, 0=последний
            generation++; //новый забег
            count = threshold; //обновление барьера
            cv.notify_all(); //подъем потоков
        } else {
            cv.wait(lk, [this, gen] { return gen != generation; }); //не последний = поток засыпает
        }
    }
};

inline Result run_once(ILock& lock, //запуск всего теста(кол-во потоков, объем, примитив) 
                       size_t threads,
                       size_t total_writes,
                       bool touch_memory = true) {
    using Clock = chrono::steady_clock;

    string table(total_writes, '.'); //ASCII table/buffer
    size_t pos = 0; //общий счётчик
    SimpleBarrier start_line(threads + 1); //ждем N потоков + 1(главный), замер когда все готовы

    auto worker = [&](size_t tid) {
        //генерация случайных чисел (чтобы процессор не соптимизировал запись)
        mt19937 rng(static_cast<uint32_t>(0x9E3779B9u ^ (tid * 2654435761u)));
        uniform_int_distribution<int> dist(33, 126);

        start_line.arrive_and_wait(); //конечная точка и ожидание всех потоков

        while (true) {
            size_t idx;
            {
                Guard g(lock); //захват блокировки (RAII обертка)
                if (pos >= total_writes) break; //критическая секция, где выход=конец работы
                idx = pos++; //получение номера и увеличение счетчика
            }
            if (touch_memory) { //запись в память
                table[idx] = static_cast<char>(dist(rng));
            }
        }
    };

    vector<thread> ts;
    ts.reserve(threads);
    for (size_t t = 0; t < threads; ++t) ts.emplace_back(worker, t); //создание потоков

    start_line.arrive_and_wait(); //синхронный старт
    auto t0 = Clock::now(); //время старта

    for (auto& th : ts) th.join(); //ожидание конца работы всех потоков

    auto t1 = Clock::now(); //время финиша
    auto mcs = chrono::duration_cast<chrono::microseconds>(t1 - t0).count(); //вычисление прошедшего времени

    bool ok = (pos == total_writes); //проверка дошел ли счетчик до конца 
    if (touch_memory && ok) { //проверка на запись всех данных в массив, если pos != total_writes - гонки
        ok = ok && (table[0] != '.') && (table[total_writes / 2] != '.') && (table.back() != '.');
    }

    Result r;
    r.name = lock.name();
    r.mcs = mcs;
    //счет пропускной способности в мкс
    r.ops_per_sec = (mcs > 0) ? (static_cast<double>(total_writes) * 1'000'000.0 / static_cast<double>(mcs)) : 0.0; 
    r.ok = ok;
    return r;
}
//функция серии тестов
inline Result run_benchmark(ILock& lock,
                            size_t threads,
                            size_t total_writes,
                            int warmup_runs = 2,
                            int measured_runs = 5) {
    for (int i = 0; i < warmup_runs; ++i) (void)run_once(lock, threads, total_writes);

    Result best;
    best.name = lock.name();
    best.mcs = (numeric_limits<long long>::max)();
    best.ok = true;

    for (int i = 0; i < measured_runs; ++i) {
        auto r = run_once(lock, threads, total_writes);
        best.ok = best.ok && r.ok; //одна ошибка=тест провален
        if (r.mcs < best.mcs) best = r; //сохранение лучшего результата
    }
    return best;
}
