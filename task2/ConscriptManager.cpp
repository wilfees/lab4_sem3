#include "ConscriptManager.hpp"
#include <random>
#include <chrono>
#include <thread>
#include <iostream>

using namespace std;

//генерация призывника
Conscript generate_random_conscript() {
    static mt19937 rng(random_device{}());
    static vector<string> names = {"Ivanov", "Petrov", "Sidorov", "Smirnov", "Kuznetsov"};
    static vector<string> specs = {"Oculist", "Surgeon", "Therapist", "Neurologist"};
    static string cats = "ABVGD"; 

    //настройки для получения случайных числе в нужном диапазоне
    uniform_int_distribution<int> name_dist(0, names.size() - 1);
    uniform_int_distribution<int> cat_dist(0, 4);
    
    Conscript c;
    //генерация фио и года рождения
    c.fio = names[name_dist(rng)];
    c.birth_date = "200" + to_string(rng() % 5) + "-01-01";

    //добавление призывнику 3 заключения врачей
    for(int i=0; i<3; ++i) {
        c.conclusions.push_back({specs[i], cats[cat_dist(rng)]});
    }
    return c;
}

//генерация всего массива (датаест)
vector<Conscript> generate_dataset(size_t size) {
    cout << "Generating data (" << size << " items)..." << endl;
    //создание вектора и заполняем элемент призывником
    vector<Conscript> data(size);
    for(auto& c : data) c = generate_random_conscript();
    return data;
}

//логика проверки
bool is_fit(const Conscript& c) {
    //проверка на заключение всех врачей
    for (const auto& doc : c.conclusions) {
        if (doc.category != 'A' && doc.category != 'B') {
            return false; //возврат если хотябы 1 потавил категорию не А,Б
        }
    }
    return true;
}

//однопоточная обработка
vector<Conscript> process_single_thread(const vector<Conscript>& input, long long& duration_us) {
    vector<Conscript> result;
    // Оптимизация (резервируем память)
    result.reserve(input.size() / 3); //~1/3 годных, чтобы лишний раз не расширялся

    auto start = chrono::steady_clock::now(); //засекается время

    //проверка (если годен добавляем в вектор)
    for (const auto& c : input) {
        if (is_fit(c)) {
            result.push_back(c);
        }
    }

    auto end = chrono::steady_clock::now(); //останавливается время

    duration_us = chrono::duration_cast<chrono::microseconds>(end - start).count(); //перевод в msc
    return result;
}

//многопоточка
void worker(const vector<Conscript>& input, vector<Conscript>& output, 
            ILock& lock, size_t start_idx, size_t end_idx) {
    //поток работает в своем диапазоне
    for (size_t i = start_idx; i < end_idx; ++i) {
        if (is_fit(input[i])) {
            //блокируется запись (если 2 потока сделают пушбек - программа упадет)
            lock.lock(); 
            output.push_back(input[i]); //записывается при закрытой двери
            lock.unlock(); //открывается дверь для других
        }
    }
}

//управление потоков
vector<Conscript> process_multi_thread(const vector<Conscript>& input, int threads_cnt, ILock& lock, long long& duration_us) {
    vector<Conscript> result;
    result.reserve(input.size() / 3); //резерв памяти для общего результата

    vector<thread> threads;
    //вычисляется размер куска для каждого потока (100 записей, 4 потока -> 25 заисей каждому)
    size_t chunk_size = input.size() / threads_cnt;

    auto start = chrono::steady_clock::now(); //старт таймера
    //запускаются потоки
    for (int i = 0; i < threads_cnt; ++i) {
        size_t start_idx = i * chunk_size; //счет границ для текущего потока
        size_t end_idx = (i == threads_cnt - 1) ? input.size() : (i + 1) * chunk_size; //для последнего берем остаток
        
        //создается поток 
        threads.emplace_back(worker, ref(input), ref(result), ref(lock), start_idx, end_idx);
    }
    //ожидание работы всех потоков
    for (auto& t : threads) {
        t.join();
    }

    auto end = chrono::steady_clock::now(); //остановка таймера
    duration_us = chrono::duration_cast<chrono::microseconds>(end - start).count();
    return result;
}