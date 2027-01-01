#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;

    sys_time<milliseconds> tp{1234ms};               // 1.234 s
    auto to_sec = round<seconds>(tp);                // nearest second: 1.234 -> 1 s
    auto to_100ms = round<duration<long, std::ratio<1, 10>>>(tp);   // nearest 0.1 s: 1.234 -> 1.2 s
    auto up = round<seconds>(sys_time<milliseconds>{1500ms});        // halfway: rounds to even -> 2 s
    std::cout << "1234ms -> round<seconds>:   " << to_sec.time_since_epoch().count() << " s\n"
              << "1234ms -> round<0.1s>:      " << to_100ms.time_since_epoch().count() / 10.0 << " s\n"
              << "1500ms -> round<seconds>:   " << up.time_since_epoch().count() << " s\n";
}
