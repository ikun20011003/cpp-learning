#include <iostream>
#include <iomanip>
#include <cmath>
#include <bitset>

// 状态判断阈值
constexpr int kStopDistanceMm{300};
constexpr int kLowBatteryPercent{20};

// 单位换算
constexpr double kMmPerMeter{1000.0};


// 机器人状态掩码
constexpr unsigned int kObstacle      = 1U << 0;
constexpr unsigned int kLowBattery    = 1U << 1;
constexpr unsigned int kSensorFault   = 1U << 2;
constexpr unsigned int kEmergencyStop = 1U << 3;

int main(){
    int distance_mm{};
    int battery_percentage{};
    int sensor_ok{};
    int emergency_stop{};
    double speed_mps{};

    unsigned int status{0};
    
    // 输入障碍物距离信息并更新状态
    std::cout << "Enter distance (mm): ";
    if(!(std::cin >> distance_mm) || 
        !std::isfinite(distance_mm) || 
        distance_mm < 0)
    {
        std::cerr << "Invalid distance!\n";
        return 1;
    }
    if(distance_mm <= kStopDistanceMm){
        status |= kObstacle;
    }

    const double distance_m = distance_mm / kMmPerMeter;

    // 输入电池剩余电量信息并更新状态
    std::cout << "Enter battery percentage: ";
    if(!(std::cin >> battery_percentage)||
        battery_percentage < 0 ||
        battery_percentage >100)
    {
        std::cerr << "Invalid battery percentage!\n";
        return 1;
    }
    if(battery_percentage <= kLowBatteryPercent){
        status |= kLowBattery;
    }


    //输入传感器状态并更新
    std::cout << "Sensor OK (1/0): ";
    if(!(std::cin >> sensor_ok) || (sensor_ok !=0 && sensor_ok !=1)){
        std::cerr << "Invalid Sensor OK!\n";
        return 1;
    }
    const bool is_sensor_ok = static_cast<bool>(sensor_ok);
    if(!is_sensor_ok){
        status |= kSensorFault;
    }


    // 输入急停状态并更新
    std::cout << "Emergency stop (1/0): ";
    if(!(std::cin >> emergency_stop) || (emergency_stop !=0 && emergency_stop !=1)){
        std::cerr << "Invalid emergency stop!\n";
        return 1;
    }
    const bool is_emergency_stop = static_cast<bool>(emergency_stop);
    if(is_emergency_stop){
        status |= kEmergencyStop;
    }

    // 输入当前移动速度
    std::cout << "Enter speed (m/s): ";
    if(!(std::cin >> speed_mps) ||
        !std::isfinite(speed_mps) ||
        speed_mps < 0)
    {
        std::cerr << "Invalid speed!\n";
        return 1;
    }


    // 打印基本信息
    std::cout << "===== Robot Monitor =====\n";
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Distance: "<< distance_m <<" m\n";
    std::cout << "Battery: "<<battery_percentage << "%\n";
    std::cout << "Current speed: "<< speed_mps <<" m/s\n";

    // 打印状态信息
    std::cout << "Status bits: "<< std::bitset<8>(status) << '\n';
    std::cout << "Status value: "<< status << "\n";



    // 打印能否运动信息
    const bool is_can_move{(status & (kObstacle | kLowBattery | kSensorFault | kEmergencyStop))==0};
    std::cout << std::boolalpha;
    std::cout << "Can move: " << is_can_move << '\n'; 
    


    // 打印告警信息
    if(status & kObstacle){
        std::cout << "[WARNING] Obstacle detected\n";
    }
    if(status & kLowBattery){
        std::cout << "[WARNING] Low battery\n";
    }
    if(status & kSensorFault){
        std::cout << "[ERROR] Sensor fault\n";
    }
    if(status & kEmergencyStop){
        std::cout << "[ERROR] Emergency stop\n";
    }



    // 打印行动信息
    if(is_can_move){
        std::cout << "Action: GO\n";
        std::cout << "Target speed: " << speed_mps << " m/s\n";
    }
    else{
        std::cout << "Action: STOP\n";
        std::cout << "Target speed: 0.000 m/s\n";
    }

    return 0;
}