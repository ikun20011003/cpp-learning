#include <iostream>
#include <cstddef>

int main(){

    int arr[5] = {1,2,3,4,5};

    for(std::size_t i = 0 ; i < std::size(arr) ; i++){
        std::cout << arr[i] << " ";
    }
    return 0;
}
