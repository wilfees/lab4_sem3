#include "Philosophers.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <string>
#include <mutex>
#include <memory>
#include <algorithm>

using namespace std;

static mutex print_mtx; 

//функция для безопасного вывода текста
void print_status(int id, const string& action) {
    lock_guard<mutex> lk(print_mtx);
    cout << "[Philosopher " << id << "] " << action << endl;
}

//жизненный цикл одного философа
void philosopher_life(int id, int left_idx, int right_idx, 
                      vector<unique_ptr<mutex>>& forks, //ссылка на массив вилок
                      PhiloSettings settings, 
                      bool* stop_flag) { //передается флаг по указателю
    
    //алгоритм дейкстры(иерархия ресурсов), чтобы избежать Deadlock, берем вилки всегда в порядке возрастания индексов.
    int first = min(left_idx, right_idx);
    int second = max(left_idx, right_idx);
    //имитация действий философов 
    while (!(*stop_flag)) {
        print_status(id, "is thinking...");
        this_thread::sleep_for(chrono::milliseconds(settings.think_time_ms));
        print_status(id, "is hungry...");
        {
            //захватываем вилки по очереди (сначала меньший индекс)
            lock_guard<mutex> lk1(*forks[first]); // *forks[first] — разыменовываем unique_ptr, чтобы получить сам mutex
            lock_guard<mutex> lk2(*forks[second]);

            print_status(id, "IS EATING! (Yum-yum)");
            this_thread::sleep_for(chrono::milliseconds(settings.eat_time_ms));
        } 
        //lock_guard уничтожаются -> mutex.unlock() -> вилки свободны
        
        print_status(id, "put down forks.");
    }
}

void run_dining_philosophers(PhiloSettings settings) {
    cout << "=== Dining Philosophers (C++11) ===" << endl;
    cout << "Philosophers: " << settings.count << endl;

    //создание вилки
    vector<unique_ptr<mutex>> forks;
    for(int i = 0; i < settings.count; ++i) {
        forks.push_back(unique_ptr<mutex>(new mutex()));
    }

    bool stop_flag = false;
    vector<thread> threads;

    //запуск философов
    for (int i = 0; i < settings.count; ++i) {
        int left = i;
        int right = (i + 1) % settings.count; //сосед справа по кругу

        threads.emplace_back(philosopher_life, 
                             i + 1, //ID
                             left, right, //индексы вилок
                             ref(forks), //ссылка на вектор вилок
                             settings, 
                             &stop_flag); //указатель на флаг
    }

    this_thread::sleep_for(chrono::seconds(settings.duration_sec));
    //Остановка
    cout << "\nTime is up! Stopping simulation...\n";
    stop_flag = true;

    //завершение потоков
    for (auto& t : threads) {
        if (t.joinable()) t.join();
    }
    
    cout << "Simulation finished." << endl;
}