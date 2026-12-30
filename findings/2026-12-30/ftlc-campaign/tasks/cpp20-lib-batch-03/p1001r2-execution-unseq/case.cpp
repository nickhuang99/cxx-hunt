// P1001R2 — std::execution::unseq (C++20, <execution>)
#include <algorithm>
#include <cstdio>
#include <execution>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> v(1000, 1);
    // unseq: unsequenced (SIMD-ish) execution policy; result must equal the sequential one
    int s = std::reduce(std::execution::unseq, v.begin(), v.end(), 0);
    std::for_each(std::execution::unseq, v.begin(), v.end(), [](int& x){ x += 1; });
    // par_unseq and unseq on a generate-like algorithm
    int total = 0;
    for (int x : v) total += x;
    std::printf("s=%d total=%d\n", s, total);
    return 0;
}
