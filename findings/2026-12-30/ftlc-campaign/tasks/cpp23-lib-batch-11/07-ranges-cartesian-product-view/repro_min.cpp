// std::ranges::cartesian_product_view is a nameable class template in C++23 ([range.cartesian.view], P2374R4)
#include <ranges>
#include <vector>
int main() { std::vector<int> a{1}, b{2}; std::ranges::cartesian_product_view v(a, b); (void)v; return 0; }
