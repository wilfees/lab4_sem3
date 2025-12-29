#include <iostream>
#include "ConscriptManager.hpp"
#include "../sync/SpinLock.hpp"
#include "../sync/Mutexlock.hpp"

using namespace std;

int main() {
    size_t data_size = 100000;
    int threads_cnt = 4;

    //генерация
    auto data = generate_dataset(data_size);
    cout << "Starting tests..." << endl << endl;

    //однопоточный тест
    long long time_single = 0;
    auto res_single = process_single_thread(data, time_single);
    
    cout << "Single-thread time: " << time_single << " us" << endl;
    cout << "Fit found: " << res_single.size() << endl;
    cout << "--------------------------------" << endl;

    //многопоточный тест
    SpinLock spin_lock;
    long long time_multi = 0;
    
    auto res_multi = process_multi_thread(data, threads_cnt, spin_lock, time_multi);

    cout << "Multi-thread time (" << spin_lock.name() << "): " << time_multi << " us" << endl;
    cout << "Fit found: " << res_multi.size() << endl;

    if (res_single.size() == res_multi.size()) {
        cout << "[OK] Results match!" << endl;
    } else {
        cout << "[ERROR] Mismatch!" << endl;
    }

    cout << "\nExample fit conscripts:" << endl;
    for (size_t i = 0; i < min((size_t)5, res_multi.size()); ++i) {
        const auto& c = res_multi[i];

        cout << c.fio << " (" << c.birth_date << ") ";

        for (const auto& doc : c.conclusions) {
            cout << doc.specialty << ":" << doc.category << " ";
        }

        cout << endl;
    }

    return 0;
}