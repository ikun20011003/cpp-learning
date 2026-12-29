#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>

constexpr int kStopDistanceMm{300};
constexpr int kLowBatteryPercent{20};

constexpr double kMmPerMeter{1000.0};

int main(){
    const int robot_id {1000};
    const std::string robot_name{"ROBOT"};

    double speed_mps{};
    int battery_percent{};
    int distance_mm{};

    std::cout << "Enter speed(m/s):";

    if(!(std::cin >> speed_mps) || 
        !std::isfinite(speed_mps) || 
        speed_mps < 0)
    {
        std::cerr << "Invalid speed!\n";
        return 1;
    }

    std::cout << "Enter distance(mm):";

    if(!(std::cin >> distance_mm) ||
        !std::isfinite(distance_mm)||
        distance_mm < 0)
    {
        std::cerr << "Invalid distance!\n";
        return 1;
    }  

    std::cout << "Enter battery percent:";

    if(!(std::cin >> battery_percent) || 
        battery_percent < 0 || 
        battery_percent > 100)
    {
        std::cerr << "Invalid battery percent!\n";
        return 1;
    }

    std::cout << "===== Robot Status =====\n";
    std::cout << "Robot ID: " << robot_id << '\n';
    std::cout << "Robot Name: " << robot_name << '\n';

    std::cout << std::fixed << std::setprecision(3);

    std::cout << "Speed: " << speed_mps << " m/s\n";
    std::cout << "Battery: " << battery_percent << " %\n";

    const double distance_m{ distance_mm / kMmPerMeter};

    std::cout << "Distance: " << distance_m << " m\n";

    const bool has_obstacle{ distance_mm <= kStopDistanceMm};

    const bool is_low_battery{ battery_percent <= kLowBatteryPercent};

    std::cout << std::boolalpha;

    std::cout << "Obstacle: " << has_obstacle <<'\n';
    std::cout << "Low Battery: " << is_low_battery <<'\n';

    if(is_low_battery || has_obstacle){
        std::cout << "Action: STOP\n"; 
    }else{
        std::cout << "Action: GO\n";
    }

    return 0;
}