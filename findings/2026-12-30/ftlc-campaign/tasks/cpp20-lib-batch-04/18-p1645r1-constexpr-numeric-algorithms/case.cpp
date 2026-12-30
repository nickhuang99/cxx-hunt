// P1645R1 constexpr for numeric algorithms
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/numeric_groups.html (numeric: accumulate, iota, inner_product, adjacent_difference, partial_sum)
// Why: numeric algorithms usable in constant evaluation (compile-time aggregations).
#include <numeric>
#include <array>
#include <cstdio>

constexpr int test_iota() {
    std::array<int, 5> a{};
    std::iota(a.begin(), a.end(), 10);
    return a[0] + a[4];
}
static_assert(test_iota() == 24);

constexpr int test_accumulate() {
    int a[4] = {1,2,3,4};
    return std::accumulate(a, a + 4, 0);
}
static_assert(test_accumulate() == 10);

constexpr int test_inner_product() {
    int a[3] = {1,2,3}, b[3] = {4,5,6};
    return std::inner_product(a, a + 3, b, 0);
}
static_assert(test_inner_product() == 32);

constexpr int test_partial_sum() {
    int a[4] = {1,2,3,4}, out[4] = {};
    std::partial_sum(a, a + 4, out);
    return out[0] + out[1] + out[2] + out[3];
}
static_assert(test_partial_sum() == 20);

constexpr int test_adjacent_difference() {
    int a[4] = {1,4,9,16}, out[4] = {};
    std::adjacent_difference(a, a + 4, out);
    return out[0] + out[1] + out[2] + out[3];
}
static_assert(test_adjacent_difference() == 1 + 3 + 5 + 7);

int main() {
    printf("%d %d %d %d %d\n", test_iota(), test_accumulate(), test_inner_product(),
           test_partial_sum(), test_adjacent_difference());
    return 0;
}
