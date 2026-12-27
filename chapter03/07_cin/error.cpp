//输入格式错误，输入流会进入失败状态

#include <iostream>

int main(){
    int distance_cm = 0;
    std::cout << "Enter distance :" << '\n';

    if(!(std::cin >> distance_cm)){
        std::cerr << "Invalid input!" << '\n';

        return 1;
    }
    
    std :: cout << "distace = " << distance_cm << '\n';

    return 0;
}