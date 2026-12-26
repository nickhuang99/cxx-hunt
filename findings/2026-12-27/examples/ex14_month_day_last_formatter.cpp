#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;
    // month_day_last: the last day of February
    const month feb{2};
    const month_day_last mdl{feb};
    std::cout << std::format("{:%b}", mdl) << '\n'   // Feb
              << std::format("{}", mdl) << '\n';     // Feb/last
}
