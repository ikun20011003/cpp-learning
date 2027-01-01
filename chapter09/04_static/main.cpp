#include <iostream>

void count_calls()
{
    static int count = 0;

    ++count;

    std::cout << count << '\n';
}

int main()
{
    count_calls();
    count_calls();
    count_calls();

    return 0;
}