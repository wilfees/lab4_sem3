#include <iostream>
#include "Philosophers.hpp"

using namespace std;

int main() {
    PhiloSettings settings;
    settings.count = 5; //5 философов
    settings.duration_sec = 10; //едят 10 секунд
    
    run_dining_philosophers(settings);
   
    return 0;
}