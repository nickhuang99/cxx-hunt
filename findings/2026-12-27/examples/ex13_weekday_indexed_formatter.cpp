#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;
    // weekday_indexed: the 2nd Tuesday of a month (%a = name, %u = index)
    const weekday_indexed wi{Tuesday, 2};
    std::cout << std::format("{:%a %u}", wi) << '\n'   // Tue 2
              << std::format("{}", wi) << '\n';        // Tue[2]
}
