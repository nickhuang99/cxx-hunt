#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;
    std::cout << std::format("{:%a}", weekday{3}) << '\n'
              << std::format("{:%A}", weekday{3}) << '\n';
}
