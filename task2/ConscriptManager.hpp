#pragma once
#include "Entities.hpp"
#include "../sync/Ilock.hpp"
#include <vector>

using namespace std;

Conscript generate_random_conscript(); //создает и возвращает призывника
vector<Conscript> generate_dataset(size_t size); //массив случайных призывников

bool is_fit(const Conscript& c); //годные призывники

vector<Conscript> process_single_thread(const vector<Conscript>& input, long long& duration_us); //процесс работы потоков по времени(однопоточка)

vector<Conscript> process_multi_thread(const vector<Conscript>& input, //многопоточка работа
                                       int threads_cnt, 
                                       ILock& lock, 
                                       long long& duration_us);