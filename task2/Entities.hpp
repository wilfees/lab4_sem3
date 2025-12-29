#pragma once
#include <string>
#include <vector>

using namespace std;

struct DoctorConclusion {
    string specialty;
    char category; // 'A', 'B', 'V', 'G', 'D'
};

struct Conscript {
    string fio;
    string birth_date;
    vector<DoctorConclusion> conclusions;
};