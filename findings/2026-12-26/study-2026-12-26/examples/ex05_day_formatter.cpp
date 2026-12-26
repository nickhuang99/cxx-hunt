#include <chrono>
#include <format>
#include <iostream>
#include <locale>
#include <sstream>

int main()
{
    using namespace std::chrono;

    // 1) The boundary: day formats only its number (%d / %e), even with L.
    //    There is no localized day name -- contrast month/weekday below.
    try {
        std::locale::global(std::locale("zh_CN.utf8"));
    } catch (const std::exception&) {
        // locale not installed: fall through with the classic "C" locale
    }
    std::cout << "day {:%d}  = " << std::format("{:%d}", day{15}) << '\n'
              << "day {:L%d} = " << std::format("{:L%d}", day{15}) << '\n'
              << "month {:L%b} = " << std::format("{:L%b}", month{3}) << '\n';

    // 2) day is a type-safe 1-31: ok() is the validity check, parse() rejects
    //    a day that does not exist in the calendar.
    std::cout << std::boolalpha
              << "day{30}.ok() = " << day{30}.ok() << '\n'
              << "day{32}.ok() = " << day{32}.ok() << '\n';

    std::istringstream bad{"2026-02-30"}, good{"2026-02-28"};
    year_month_day ymd;
    if (bad >> parse("%Y-%m-%d", ymd))
        std::cout << "parsed " << ymd << '\n';
    else
        std::cout << "rejected 2026-02-30\n";
    if (good >> parse("%Y-%m-%d", ymd))
        std::cout << "parsed " << ymd << '\n';
}
