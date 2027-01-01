#include <iostream>
#include <cstring>

int main(){

    // 追加+=
    std::string str1 = "hello ";

    std::string str2 = "world";

    str1 += str2;

    str1 += '!';

    str1 += "C++";

    // append
    std::string str3 = "I love";

    str3.append("you");


    return 0;
}