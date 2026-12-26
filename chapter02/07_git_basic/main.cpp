#include <iostream>

bool should_stop(int distance_cm){
    return distance_cm <= 30;
}

int main(){
    int distance_cm = 31;

    if(should_stop(distance_cm)){
        std::cout << "STOP!!!" << std::endl;
    }else{
        std::cout << "GO!!!" << std::endl;
    }

    return 0;
}
