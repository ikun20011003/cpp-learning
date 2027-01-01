#include <iostream>
#include <cstring>

int main(){
    // 定义与初始化
    std::string s1 = "hello";

    std::string s2 = s1;

    std::string s3{"hello"};

    std::string s4("hello");

    std::string s5(10,'A');

    std::string s6;

    return 0;
}
