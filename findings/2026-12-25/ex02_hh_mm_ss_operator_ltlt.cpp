#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono_literals;

    std::cout << std::chrono::hh_mm_ss{1h + 2min + 3s} << '\n'
              << std::chrono::hh_mm_ss{1h + 2min + 3s + 500ms} << '\n'
              << std::chrono::hh_mm_ss{-1h - 2min - 3s} << '\n';
}
