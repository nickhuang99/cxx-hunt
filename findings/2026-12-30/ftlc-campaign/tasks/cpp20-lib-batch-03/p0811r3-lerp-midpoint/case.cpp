// P0811R3 — std::lerp() and std::midpoint() (C++20, <cmath> / <numeric>)
#include <cmath>
#include <cstdio>
#include <numeric>
#include <limits>
#include <type_traits>
#include <cstddef>

int main() {
    static_assert(std::is_same_v<decltype(std::midpoint(2, 4)), int>);
    static_assert(std::is_same_v<decltype(std::midpoint(2.0, 4.0)), double>);
    static_assert(std::is_same_v<decltype(std::lerp(0.0, 1.0, 0.5)), double>);

    int m1 = std::midpoint(2, 4);
    int m2 = std::midpoint(2, 5);
    // midpoint avoids overflow for large integral values
    long long big = std::midpoint<long long>(std::numeric_limits<long long>::max() - 2,
                                             std::numeric_limits<long long>::max() - 1);
    // midpoint for pointers
    int arr[10] = {};
    int* pm = std::midpoint(arr, arr + 10);
    ptrdiff_t pidx = pm - arr;

    double l0 = std::lerp(0.0, 1.0, 0.25);
    double l1 = std::lerp(2.0, 4.0, 0.5);
    // lerp is monotonic and handles t exactly at 0/1 and out of range
    double l2 = std::lerp(2.0, 4.0, 0.0);
    double l3 = std::lerp(2.0, 4.0, 1.0);
    // constexpr lerp/midpoint (P0811R3: constexpr)
    static_assert(std::midpoint(2, 4) == 3);
    static_assert(std::lerp(0.0, 1.0, 0.5) == 0.5);

    std::printf("m1=%d m2=%d big=%lld pidx=%ld l0=%.4f l1=%.4f l2=%.1f l3=%.1f\n",
                m1, m2, big, (long)pidx, l0, l1, l2, l3);
    return 0;
}
