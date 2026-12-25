#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;

    constexpr year_month ym{year{2024}, month{1}};

    std::cout << std::format("{:%Y-%m}", ym) << '\n'
              << std::format("{:%b %Y}", ym) << '\n';
}
