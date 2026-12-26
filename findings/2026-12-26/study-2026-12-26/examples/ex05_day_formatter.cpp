#include <chrono>
#include <format>
#include <iostream>

int main()
{
    const std::chrono::day d{15};
    std::cout << std::format("{:%d}", d) << '\n'
              << std::format("{:%e}", d) << '\n';
}
