#include <iostream>
#include <cstring>

int main(){
    // 最后一个字符 `'\0'` 称为空字符（Null Character）
    // 用于标记字符串结束的位置
    char messages[6] = {'h','e','l','l','o','\0'};
    

    // 是一个合法的字符数组，但其中没有字符串结束标志
    // 不能直接作为完整的 C 风格字符串使用
    char letters[5] = {'H', 'e', 'l', 'l', 'o'};


    // 初始化方式2:字符串初始化
    char message[] = "hello";

    // 注意结尾的'\0'
    //
    // char message1[5] = "hello"; 放不下

    // 当使用 `std::cout` 输出 C 风格字符串时，会从第一个字符开始读取，直到遇到 `'\0'` 为止。

    char message2[6] = {'h','e','l','l','o','\0'};
    char message3[6] = {'h','e','\0','l','l','o'};

    std::cout << message2 << '\n'; // hello
    std::cout << message3 << '\n'; // he


    // 可以使用 `std::cin.getline()` 读取一整行字符。
    char message4[50]{};
    
    if(!(std::cin.getline(message4,sizeof(message4)))){
        std::cerr << "Invalid input!\n";
        return 1;
    }


    std::cout << "sizeof(message4):" << sizeof(message4);
    std::cout << "std::strlen(message):"<<std::strlen(message4);

    return 0;
}

