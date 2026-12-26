#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    // clock_cast converts a time point from one clock to another
    const sys_seconds tp = sys_days{2026y/December/26} + 0h;
    const utc_seconds u = clock_cast<utc_clock>(tp);
    const sys_seconds back = clock_cast<system_clock>(u);
    std::cout << (back == tp) << '\n';          // 1
    std::cout << u.time_since_epoch().count() << '\n';
}
