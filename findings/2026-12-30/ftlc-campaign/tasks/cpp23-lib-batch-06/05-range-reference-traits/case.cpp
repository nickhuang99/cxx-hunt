// ranges::range_reference_t / range_const_reference_t / range_rvalue_reference_t / range_common_reference_t
#include <ranges>
#include <vector>
#include <string>
#include <type_traits>
#include <cstdio>

int main() {
    using V = std::vector<int>&;
    static_assert(std::is_same_v<std::ranges::range_reference_t<V>, int&>);
    static_assert(std::is_same_v<std::ranges::range_const_reference_t<V>, const int&>);
    static_assert(std::is_same_v<std::ranges::range_rvalue_reference_t<V>, int&&>);
    static_assert(std::is_same_v<std::ranges::range_common_reference_t<V>, int&>);
    using S = std::vector<std::string>&;
    static_assert(std::is_same_v<std::ranges::range_reference_t<S>, std::string&>);
    static_assert(std::is_same_v<std::ranges::range_const_reference_t<S>, const std::string&>);
    auto tr = std::views::iota(1, 4) | std::views::transform([](int x) { return x * 2; });
    static_assert(std::is_same_v<std::ranges::range_reference_t<decltype(tr)>, int>);       // prvalue transform
    static_assert(std::is_same_v<std::ranges::range_rvalue_reference_t<decltype(tr)>, int>);
    static_assert(std::is_same_v<std::ranges::range_const_reference_t<decltype(tr)>, int>);
    int sum = 0;
    for (std::ranges::range_value_t<decltype(tr)> x : tr) sum += x;
    std::printf("sum=%d rref=%d\n", sum, (int)std::is_rvalue_reference_v<std::ranges::range_rvalue_reference_t<V>>);
    return 0;
}
