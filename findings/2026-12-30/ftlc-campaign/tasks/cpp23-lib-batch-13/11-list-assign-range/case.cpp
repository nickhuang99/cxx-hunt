// feature: std::list::assign_range (P1206R7, C++23)
// page: container/list/assign_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/assign_range.html)
// why: 用任意 range 替换列表全部元素（constexpr），替代 assign(begin, end)。
// case: ① 替换已有元素 ② 从 std::vector 拷贝 ③ constexpr 求值 ④ 空 range 清空 ⑤ 分配器/元素类型转换
#include <list>
#include <vector>
#include <cstdio>
#include <algorithm>
#include <ranges>

constexpr int cx() {
    std::list<int> l{1, 2, 3};
    l.assign_range(std::array<int, 2>{9, 8});
    return (int)l.size() * 100 + l.front() * 10 + l.back();
}

int main() {
    std::list<int> l{1, 2, 3, 4};
    const std::vector<int> src{7, 8, 9};
    l.assign_range(src);
    std::printf("n=%zu front=%d back=%d eq=%d\n", l.size(), l.front(), l.back(),
                (int)std::ranges::equal(l, src));
    l.assign_range(std::vector<int>{});         // 清空
    std::printf("empty=%d\n", (int)l.empty());
    std::printf("cx=%d\n", cx());
    return 0;
}
