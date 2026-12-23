#include <chrono>
#include <iostream>

int main()
{
    using namespace std::chrono;
    time_point<system_clock, seconds> tp{seconds(10)};
    tp += seconds(5);
    std::cout << "after +=: " << tp.time_since_epoch().count() << '\n';
    tp -= seconds(3);
    std::cout << "after -=: " << tp.time_since_epoch().count() << '\n';
}
