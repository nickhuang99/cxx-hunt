#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono_literals;

    std::cout << std::boolalpha;

    std::chrono::hh_mm_ss hms{-2h - 3min - 45s};
    std::cout << "negative: " << hms.is_negative() << '\n'
              << "hours: "     << hms.hours().count()    << '\n'
              << "minutes: "   << hms.minutes().count()  << '\n'
              << "seconds: "   << hms.seconds().count()  << '\n';

    std::chrono::hh_mm_ss ms{3h + 25min + 7s + 250ms};
    std::cout << "subseconds: " << ms.subseconds().count() << '\n';
}
