// P0972R0 — <chrono> zero(), min(), and max() should be noexcept
#include <chrono>
#include <cstdio>
#include <type_traits>

using namespace std::chrono;

struct Rep {
    long long v;
};

int main() {
    static_assert(noexcept(duration<int>::zero()));
    static_assert(noexcept(duration<int>::min()));
    static_assert(noexcept(duration<int>::max()));
    static_assert(noexcept(duration_values<int>::zero()));
    static_assert(noexcept(duration_values<int>::min()));
    static_assert(noexcept(duration_values<int>::max()));
    static_assert(noexcept(seconds::zero()));
    static_assert(noexcept(milliseconds::min()));
    static_assert(noexcept(nanoseconds::max()));
    constexpr auto z = duration<int>::zero();
    constexpr auto lo = duration<int>::min();
    constexpr auto hi = duration<int>::max();
    std::printf("z=%d lo=%d hi=%d\n", z.count(), lo.count(), hi.count());
    return 0;
}
