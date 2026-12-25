#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;

    std::cout << month_weekday{month{12}, weekday_indexed{weekday{1}, 2}} << '\n'
              << month_weekday{month{2}, weekday_indexed{weekday{3}, 1}} << '\n';
}
