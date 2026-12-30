// 06-ranges-stride-view: std::ranges::stride_view named class (not the adaptor object)
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7};
    using RV = std::views::all_t<std::vector<int>&>;
    std::ranges::stride_view<RV> sv(v, 3);
    static_assert(std::ranges::view<decltype(sv)>);
    std::printf("base=%zu stride=%d:", (size_t)std::ranges::size(sv.base()), sv.stride());
    for (int x : sv) std::printf(" %d", x);
    std::printf(" size=%zu\n", (size_t)std::ranges::size(sv));
    return 0;
}
