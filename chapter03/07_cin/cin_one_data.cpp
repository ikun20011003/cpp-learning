// 语法：
// std::cin >> 变量;

#include <iostream>

int main()
{
    int age = 0;

    std::cout << "Please enter your age: ";
    std::cin >> age;

    std::cout << "Your age is " << age << '\n';

    return 0;
}
