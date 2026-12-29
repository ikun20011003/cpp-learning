#include <iostream>

bool should_stop(int distance_cm)
{
    return distance_cm <= 30;
}

void check_distance(int distance_mm)
{
    int distance_cm = distance_mm / 10;

    bool stop = should_stop(distance_cm);

    std::cout << distance_mm << " mm -> ";

    if (stop)
    {
        std::cout << "STOP\n";
    }
    else
    {
        std::cout << "GO\n";
    }
}

int main()
{
    check_distance(300);
    check_distance(301);
    check_distance(310);

    return 0;
}
