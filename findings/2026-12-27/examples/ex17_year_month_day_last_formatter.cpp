#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;
    // 2024 is a leap year: February last day is the 29th
    const month feb{2};
    const month_day_last mdl{feb};
    const year_month_day_last ymdl{2024y, mdl};
    std::cout << std::format("{:%Y-%m-%d}", ymdl) << '\n'   // 2024-02-29
              << std::format("{}", ymdl) << '\n';           // 2024/Feb/last
}
