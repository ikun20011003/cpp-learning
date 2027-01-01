#include <iostream>
#include <iterator>
#include <cstddef>

int main(){
    int arr[3][4] ={
        {1, 2, 3, 0},
        {4, 5, 6, 0},
        {7, 8, 9, 0}
    };

    for(std::size_t row = 0 ; row < std::size(arr) ; ++row){
        for(std::size_t col = 0 ; col < std::size(arr[0]) ; ++col){
            std::cout << arr[row][col] << " ";
        }
        std::cout << '\n';
    }

    return 0;
}