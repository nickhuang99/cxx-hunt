// feature: std::list::prepend_range (P1206R7, C++23)
// page: container/list/prepend_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/prepend_range.html)
// why: 在 begin() 之前按原顺序插入整个 range（不反转）。
// case: cppreference 例（list{0,1,2,3} prepend {-3,-2,-1} + assert 顺序）+ 空 range 不变 + prepend 自己? 不（UB）
#include <list>
#include <vector>
#include <cstdio>
#include <algorithm>

int main() {
    std::list<int> c{0, 1, 2, 3};
    const std::vector<int> rg{-3, -2, -1};
    c.prepend_range(rg);
    bool ok1 = std::ranges::equal(c, std::vector{-3, -2, -1, 0, 1, 2, 3});
    c.prepend_range(std::vector<int>{});
    bool ok2 = std::ranges::equal(c, std::vector{-3, -2, -1, 0, 1, 2, 3});
    std::printf("ok1=%d ok2=%d size=%zu front=%d\n", (int)ok1, (int)ok2, c.size(), c.front());
    return 0;
}
