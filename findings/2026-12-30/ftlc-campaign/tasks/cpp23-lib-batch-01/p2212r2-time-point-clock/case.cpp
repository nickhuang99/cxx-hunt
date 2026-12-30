// P2212R2 Relaxing requirements for time_point<>::clock
#include <chrono>
#include <cstdio>
struct MyClock {
    using rep = long long;
    using period = std::nano;
    using duration = std::chrono::duration<rep, period>;
    using time_point = std::chrono::time_point<MyClock>;
    static constexpr bool is_steady = true;
    static time_point now() { return time_point{duration{0}}; }
};
int main() {
    // time_point whose Duration (seconds) differs from Clock::duration (nanoseconds)
    std::chrono::time_point<MyClock, std::chrono::seconds> tp{std::chrono::seconds{5}};
    std::printf("%lld\n", (long long)tp.time_since_epoch().count());
    // time_point with non-default clock and default duration still works
    auto n = MyClock::now();
    std::printf("%d\n", (int)(n.time_since_epoch().count() == 0));
}
