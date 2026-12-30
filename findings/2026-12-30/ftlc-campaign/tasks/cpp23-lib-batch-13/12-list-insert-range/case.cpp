// feature: std::list::insert_range (P1206R7, C++23)
// page: container/list/insert_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/insert_range.html)
// why: 在任意位置插入 range，返回指向第一个插入元素的迭代器（空 range → 返回 pos）。
// case: cppreference 例（list{1,2,3,4} 在位置 2 插 {-1,-2,-3}）+ 空 range 返回 pos + 在 end() 插入
#include <list>
#include <vector>
#include <cstdio>
#include <algorithm>
#include <iterator>

int main() {
    std::list<int> c{1, 2, 3, 4};
    auto pos = std::next(c.begin(), 2);
    const std::vector<int> rg{-1, -2, -3};
    auto it = c.insert_range(pos, rg);
    std::printf("first=%d ok=%d\n", *it, (int)std::ranges::equal(c, std::vector{1, 2, -1, -2, -3, 3, 4}));

    // 空 range → 返回 pos
    auto pos2 = std::next(c.begin(), 1);
    auto it2 = c.insert_range(pos2, std::vector<int>{});
    std::printf("empty_ret_pos=%d", (int)(it2 == pos2));
    // 在 end() 插入
    auto it3 = c.insert_range(c.end(), std::vector<int>{99});
    std::printf(" end_ins=%d back=%d size=%zu\n", (int)(*it3 == 99), c.back(), c.size());
    return 0;
}
