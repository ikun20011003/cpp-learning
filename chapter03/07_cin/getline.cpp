//使用 std::cin >> 读取字符串时，默认会在遇到空白字符时停止
// 要读取包含空格的整行文本，可以使用 std::getline()

#include <iostream>
#include <string>

int main()
{
    std::string name;

    std::cout << "Enter your name: ";
    // std::cin >> name;
    std::getline(std::cin, name);
    
    std::cout << "Hello, " << name << '\n';

    return 0;
}