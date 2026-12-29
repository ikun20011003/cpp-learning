#include <iostream>

int main()
{
    int a = 0b1010; // 0b二进制
    int b = 012; // 0八进制
    int c = 10;
    int d = 0xA; // 0x十六进制

    std::cout << a << '\n';
    std::cout << b << '\n';
    std::cout << c << '\n';
    std::cout << d << '\n';

    return 0;
}