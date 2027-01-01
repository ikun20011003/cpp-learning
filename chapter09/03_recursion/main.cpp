/*

返回值类型 函数名（参数）{
    if(终止条件){
        return 基本结果;
    }
    return 使用更小规模的参数进行递归调用;
}

*/


#include <iostream>

long long factorial(int num){
    if(num == 0){
        return 1;
    }

    return num*factorial(num-1);

}

int main(){

    int num{};
    std::cout << "Enter num(0-20):";
    if(!(std::cin >> num) || num < 0 || num > 20){
        std::cerr << "Invalid input!\n";
        return 1;
    }

    std::cout <<factorial(num);

    return 0;
}