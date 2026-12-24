#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;

    std::cout << month_day{month{12}, day{25}}   << '\n'
              << month_day{month{2},  day{29}}   << '\n';
}
