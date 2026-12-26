#include <chrono>
#include <format>
#include <iostream>
#include <sstream>

int main()
{
    using namespace std::chrono;

    // day is a type-safe 1-31: construction never throws, ok() is the check
    std::cout << std::boolalpha
              << "day{15}.ok() = " << day{15}.ok() << '\n'
              << "day{30}.ok() = " << day{30}.ok() << '\n'
              << "day{32}.ok() = " << day{32}.ok() << '\n'
              << "day{0}.ok()  = " << day{0}.ok()  << '\n';

    // format() prints the stored value without validating it
    std::cout << std::format("{:%d}", day{15}) << '\n';

    // parse() rejects a calendar date that does not exist
    std::istringstream bad{"2026-02-30"}, good{"2026-02-28"};
    year_month_day ymd;
    if (bad >> parse("%Y-%m-%d", ymd))
        std::cout << "parsed " << ymd << '\n';
    else
        std::cout << "rejected 2026-02-30\n";
    if (good >> parse("%Y-%m-%d", ymd))
        std::cout << "parsed " << ymd << '\n';
}
