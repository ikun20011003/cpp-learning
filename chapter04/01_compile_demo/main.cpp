#include <iostream>

#include "distance.hpp"

int main()
{
    int distance_cm = 0;

    std::cout << "Enter distance (cm): ";

    if (!(std::cin >> distance_cm) || distance_cm < 0)
    {
        std::cerr << "Invalid distance!\n";

        return 1;
    }

    if (should_stop(distance_cm))
    {
        std::cout << "STOP\n";
    }
    else
    {
        std::cout << "GO\n";
    }

    return 0;
}
