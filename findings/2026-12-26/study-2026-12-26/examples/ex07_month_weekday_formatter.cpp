#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;
    const month_weekday mwd{month{12}, weekday_indexed{weekday{1}, 2}};
    std::cout << std::format("{:%b}", mwd) << '\n'
              << std::format("{:%a}", mwd) << '\n'
              << std::format("{}", mwd) << '\n';
}
