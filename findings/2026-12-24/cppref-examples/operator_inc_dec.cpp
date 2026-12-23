#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    time_point<system_clock, seconds> tp{seconds(10)};
    ++tp;
    std::cout << "after ++tp: " << tp.time_since_epoch().count() << '\n';
    std::cout << "tp++ returned: " << (tp++).time_since_epoch().count() << '\n';
    std::cout << "now: " << tp.time_since_epoch().count() << '\n';
    --tp;
    std::cout << "after --tp: " << tp.time_since_epoch().count() << '\n';
    std::cout << "tp-- returned: " << (tp--).time_since_epoch().count() << '\n';
    std::cout << "now: " << tp.time_since_epoch().count() << '\n';
}
