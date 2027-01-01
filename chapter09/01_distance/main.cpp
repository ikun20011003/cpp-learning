#include <iostream>
#include "distacne.hpp"

int main(){
    int distance_mm{};

    std::cout << "Enter distance(mm):";

    if(!(std::cin >> distance_mm) || distance_mm < 0){
        std::cerr << "Invalid distance!\n";\
        return 1;
    }

    if(should_stop(distance_mm)){
        std::cout << "STOP!\n";
    }
    else{
        std::cout << "G0!\n";
    }

    return 0;
}