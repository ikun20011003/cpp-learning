/*
    命名空间语法
namespace 名字{

}

*/


#include <iostream>

namespace motor{
    void start(){
        std::cout << "MOTOR START!!!" << std::endl;        
    }
}

namespace camera{
    void start(){
        std::cout << "CAMERA START!!!" << std::endl;        
    }
}


int main(){

    motor::start();
    camera::start();

    return 0;

}