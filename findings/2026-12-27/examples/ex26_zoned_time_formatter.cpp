#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;
    // zoned_time pairs a time point with a time zone
    const zoned_time zt{"UTC", sys_days{2026y/December/26} + 9h + 30min};
    std::cout << std::format("{:%Y-%m-%d %H:%M}", zt) << '\n'   // 2026-12-26 09:30
              << std::format("{:%Z}", zt) << '\n';              // UTC
}
