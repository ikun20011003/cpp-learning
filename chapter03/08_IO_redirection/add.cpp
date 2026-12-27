#include <iostream>

int main(){
    int a,b;

    if(!(std::cin >> a >> b)){
        std::cerr << "Invalid input!" << '\n';
        return 1;
    }

    std::cout << "a + b = " << a+b << std::endl;

    return 0;
}
