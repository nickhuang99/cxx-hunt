#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    std::cout << month_day_last{February} << '\n'   // Feb/last
              << month_day_last{December} << '\n';
}
