#include <iostream>

int main(){
    
    // 1. 基本语法
    // auto 变量名 = 值

    // 2. auto 必须初始化
    // auto number;错误
    // auto number = 10; 正确

    // 3. auto 不会动态改变数据类型
    auto number = 3;
    number = 3.14; //number 还是int 类型 因此 3.14 会被窄化

    // 4. auto 不会自动继承const 的属性
    const int a = 100;

    auto b = a; 

    b = 10; // b的数值完全可修改

    // 5. auto 花括号初始化
    auto c = {1}; // 这里的c是列表类型

    auto d{10}; // 这里的d才是int类型

    return 0;
}
