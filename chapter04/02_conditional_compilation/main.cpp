#include <iostream>
using namespace std;

int main(){
    #ifdef DEBUG
        std::cout << "Debug mode!\n";
    #else
        std::cout << "Normal mode!\n";
    #endif
    return 0;
}