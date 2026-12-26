#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    const hh_mm_ss hms{3723s};   // 1h 2min 3s
    std::cout << hms.hours().count() << "h "
              << hms.minutes().count() << "min "
              << hms.seconds().count() << "s\n";
    std::cout << hms.to_duration().count() << "s\n";
    std::cout << hms.is_negative() << '\n';
}
