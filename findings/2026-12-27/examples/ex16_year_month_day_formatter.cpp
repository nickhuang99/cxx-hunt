#include <chrono>
#include <format>
#include <iostream>

int main()
{
    using namespace std::chrono;
    const year_month_day ymd{2026y, December, 26d};
    std::cout << std::format("{:%Y-%m-%d}", ymd) << '\n'   // 2026-12-26
              << std::format("{:%Y %b %d}", ymd) << '\n'   // 2026 Dec 26
              << std::format("{}", ymd) << '\n';           // 2026-12-26
}
