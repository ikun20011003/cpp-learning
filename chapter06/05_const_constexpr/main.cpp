#include <iostream>

int main(){
    int number;

    if(!(std::cin >> number)){
        std::cout << "Invalid input";
        return 1;
    }

    // const 修饰的常量的数值可以在运行时确定
    const int number_1 = number;

    // constexpr 修饰的常量在编译时就要确定
    constexpr int number_2 = number;


    std::cout << "number_1 = " << number_1;
    std::cout << "number_2 = " << number_2;

    return 0;
}