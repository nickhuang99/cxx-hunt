#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    time_point<system_clock, milliseconds> tp;
    time_point<system_clock, milliseconds> tp2(milliseconds(2500));
    printf("%lld %lld %d\n", (long long)tp.time_since_epoch().count(),
           (long long)tp2.time_since_epoch().count(), (int)(tp < tp2));
    return 0;
}
