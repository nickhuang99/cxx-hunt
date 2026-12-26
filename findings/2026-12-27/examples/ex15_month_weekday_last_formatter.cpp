#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;
    // month_weekday_last: the last Friday of December
    const month dec{12};
    const weekday_last friday{Friday};
    const month_weekday_last mwl{dec, friday};
    std::cout << std::format("{:%b %a}", mwl) << '\n'   // Dec Fri
              << std::format("{}", mwl) << '\n';        // Dec/Fri[last]
}
