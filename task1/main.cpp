#include "sync/Mutexlock.hpp"
#include "sync/Semaphore.hpp"
#include "sync/SpinLock.hpp"
#include "sync/Monitor.hpp"
#include "bench/Benchmark.hpp"
#include "sync/Barrier.hpp"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <thread>
#include <vector>

using namespace std;

int main() {
    const size_t threads = max<size_t>(2, thread::hardware_concurrency()); //генератор потоков
    const size_t total_writes = 100000; //общий объем работы 

    cout << "threads=" << threads << ", total_writes=" << total_writes << "\n\n";

    MutexLock mtx;
    BinarySemaphoreLock sem;
    SpinLock spin;
    SpinLockSpinWait spw;
    MonitorLock mon;
    BarrierLock bar_lock;

    vector<Result> results;
    results.push_back(run_benchmark(mtx, threads, total_writes));
    results.push_back(run_benchmark(sem, threads, total_writes));
    results.push_back(run_benchmark(bar_lock, threads, total_writes));
    results.push_back(run_benchmark(spin, threads, total_writes));
    results.push_back(run_benchmark(spw, threads, total_writes));
    results.push_back(run_benchmark(mon, threads, total_writes));

    cout << left
              << setw(18) << "primitive"
              << right << setw(12) << "time(mcs)"
              << setw(16) << "ops/sec"
              << setw(8)  << "ok"
              << "\n";

    for (const auto& i : results) {
        cout << left
                  << setw(18) << i.name
                  << right << setw(12) << i.mcs
                  << setw(16) << static_cast<long long>(i.ops_per_sec)
                  << setw(8)  << (i.ok ? "+" : "-")
                  << "\n";
    }
    return 0;
}
