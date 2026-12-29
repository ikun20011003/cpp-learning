#include <iostream>

int main(){
    double speed = 3.75;

    //语法：
    // static_cast<数据类型>（要进行数据类型转换的东西）;
    int result = static_cast<int>(speed);

    std::cout << result << '\n';


    return 0;
}