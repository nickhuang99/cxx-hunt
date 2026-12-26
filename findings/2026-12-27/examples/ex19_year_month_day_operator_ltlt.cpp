#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    const year_month_day ymd{2026y, December, 26d};
    std::cout << ymd << '\n';                       // 2026-12-26
    const year_month_day bad{2026y, February, 30d};
    std::cout << bad << '\n';                       // 2026-02-30 is not a valid date
}
