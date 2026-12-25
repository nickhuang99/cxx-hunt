#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;

    std::cout << year_month{year{2024}, month{1}} << '\n'
              << year_month{year{2024}, month{12}} << '\n'
              << year_month{year{2025}, month{6}} << '\n';
}
