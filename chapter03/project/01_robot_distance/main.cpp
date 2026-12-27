// 模拟一辆移动机器人，根据用户输入的障碍物距离判断当前应该采取的行动。

// | 障碍物距离                   | 判断结果 |
// | ---------------------------- | -------- |
// | 小于 0 cm                    | 数据异常 |
// | 0～30 cm                     | 停止     |
// | 大于 30 cm 且小于等于 100 cm | 减速     |
// | 大于 100 cm                  | 前进     |

#include <iostream>

int main(){

    int distance_cm = 0;

  //  std::cout << "Enter distance(cm):" << '\n';

    if(!(std::cin >> distance_cm)){
        std::cerr << "Invalid input!" << '\n';
        return 1;
    }

    if(distance_cm < 0){
        std::cout << "Invalid distance!" << std::endl; 
    }
    else if(distance_cm <= 30){
        std::cout << "STOP!!!" << std::endl;
    }
    else if(distance_cm <= 100){
        std::cout << "SLOW DOWN!!!" << std::endl;
    }
    else{
        std::cout << "GO!!!" << std::endl;
    }

    return 0;
}


