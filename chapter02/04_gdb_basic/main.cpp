#include <iostream>

void stop(){
    std::cout << "STOP！！！"<< std::endl;
}

int main(){
    int distance{30};

    if(distance <= 30){
        stop();
    }
    return 0;
}


