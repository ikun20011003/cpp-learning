#include <iostream>

int main(){

    char letters[5] = {'H', 'e' ,'l' , 'l' , 'o'};

    //可以通过下标访问其中的字符
    std::cout << letters[0];

    //也可以通过下标修改其中的元素
    letters[0] = 'h'; 
    
    return 0;
}