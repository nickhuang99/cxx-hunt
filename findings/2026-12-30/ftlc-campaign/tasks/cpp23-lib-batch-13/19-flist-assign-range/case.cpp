// feature: std::forward_list::assign_range (P1206R7, C++23)
// page: container/forward_list/assign_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/forward_list/assign_range.html)
// why: 单向链表用 assign_range 替换全部元素；无 size()，用 ranges::distance 校验。
// case: cppreference 例（forward_list{3,1,4} assign_range(list{2,7,1})）+ 空 range 清空 + constexpr
#include <forward_list>
#include <list>
#include <vector>
#include <cstdio>
#include <algorithm>
#include <iterator>
#include <ranges>

int main() {
    const auto source = std::list{2, 7, 1};
    auto dest = std::forward_list{3, 1, 4};
    dest.assign_range(source);
    bool ok = std::ranges::equal(dest, source);
    dest.assign_range(std::vector<int>{});
    bool empty = dest.empty();
    std::printf("ok=%d empty=%d\n", (int)ok, (int)empty);

    // 泛型：单遍 input range
    dest.assign_range(std::views::iota(10, 14));
    std::printf("n=%ld:", std::distance(dest.begin(), dest.end()));
    for (int x : dest) std::printf(" %d", x);
    std::printf("\n");
    return 0;
}
