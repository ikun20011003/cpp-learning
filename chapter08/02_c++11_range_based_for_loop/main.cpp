#include <iostream>

int main(){
    int distances[] = {100,200,300,400,500};

    for(int distance : distances){
        std::cout << distance << " ";
    }
    return 0;
}