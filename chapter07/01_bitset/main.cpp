#include <iostream>
#include <bitset>

int main(){

    unsigned int a{12};
    unsigned int b{10};

    std::cout << "a      = " << std::bitset<8>(a) << '\n';
    std::cout << "b      = " << std::bitset<8>(b) << '\n';
    std::cout << "a & b  = " << std::bitset<8>(a & b) << '\n';
    std::cout << "a | b  = " << std::bitset<8>(a | b) << '\n';
    std::cout << "a ^ b  = " << std::bitset<8>(a ^ b) << '\n';
    std::cout << "~a     = " << std::bitset<8>(~a ) << '\n';
    std::cout << "a << 1 = " << std::bitset<8>(a << 1) << '\n';
    std::cout << "a >> 1 = " << std::bitset<8>(a >> 1) << '\n';

    return 0;
}