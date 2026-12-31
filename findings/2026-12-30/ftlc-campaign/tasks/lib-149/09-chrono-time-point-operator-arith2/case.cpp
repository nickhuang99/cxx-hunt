#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    time_point<system_clock, seconds> tp(seconds(10));
    time_point<system_clock, seconds> tp2 = tp + seconds(5);
    time_point<system_clock, seconds> tp3 = tp2 - seconds(2);
    seconds diff = tp2 - tp;
    printf("%lld %lld %lld\n", (long long)tp2.time_since_epoch().count(),
           (long long)tp3.time_since_epoch().count(), (long long)diff.count());
    return 0;
}
