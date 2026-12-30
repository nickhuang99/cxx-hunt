// std::ranges::stride_view is a nameable class template in C++23 ([range.stride.view], P1899R3)
#include <ranges>
#include <vector>
int main() { std::vector<int> v{1, 2, 3}; std::ranges::stride_view<std::views::all_t<std::vector<int>&>> sv(v, 2); (void)sv; return 0; }
