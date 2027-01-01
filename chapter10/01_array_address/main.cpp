#include <iostream>

int main(){

    int arr[5] = {1,2,3,4,5};

    for(int i = 0 ; i  < 5 ; i++){
        std::cout << "arr[" << i << "]的数值是：" << arr[i] << ",地址是:" << &arr[i] << '\n';
    }
    
    return 0;
}