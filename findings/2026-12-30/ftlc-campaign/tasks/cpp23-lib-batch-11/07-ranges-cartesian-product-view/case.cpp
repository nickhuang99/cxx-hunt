// 07-ranges-cartesian-product-view: std::ranges::cartesian_product_view named class
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> a{1, 2}, b{3, 4};
    std::ranges::cartesian_product_view v(a, b);
    static_assert(std::ranges::view<decltype(v)>);
    std::printf("size=%zu:", (size_t)std::ranges::size(v));
    for (auto const& t : v) std::printf(" (%d,%d)", std::get<0>(t), std::get<1>(t));
    std::printf(" first=(%d,%d)\n", std::get<0>(*v.begin()), std::get<1>(*v.begin()));
    return 0;
}
