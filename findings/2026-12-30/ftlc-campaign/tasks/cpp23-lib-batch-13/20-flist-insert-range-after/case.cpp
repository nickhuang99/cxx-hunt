// feature: std::forward_list::insert_range_after (P1206R7, C++23)
// page: container/forward_list/insert_range_after (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/forward_list/insert_range_after.html)
// why: 单向链表只能在「之后」插入；返回指向最后插入元素的迭代器（空 range 返回 pos）。
// case: cppreference 例（forward_list{1,2,3,4}, pos=next(cbegin()), rg{-1,-2,-3}）
//       + return 指向最后插入元素 + 空 range 返回 pos + before_begin() 插入
#include <forward_list>
#include <vector>
#include <cstdio>
#include <algorithm>
#include <iterator>

int main() {
    auto c = std::forward_list{1, 2, 3, 4};
    auto pos = std::next(c.cbegin());
    const std::vector<int> rg{-1, -2, -3};
    auto it = c.insert_range_after(pos, rg);
    bool ok = std::ranges::equal(c, std::vector{1, 2, -1, -2, -3, 3, 4});
    bool ret_last = (*it == -3);

    // 空 range → 返回 pos
    auto pos2 = std::next(c.cbegin());
    auto it2 = c.insert_range_after(pos2, std::vector<int>{});
    bool empty_ret = (it2 == pos2);

    // before_begin() 插入到最前
    auto itb = c.insert_range_after(c.before_begin(), std::vector<int>{0});
    bool b_ok = (c.front() == 0) && (*itb == 0);
    std::printf("ok=%d ret_last=%d empty_ret=%d b_ok=%d n=%ld\n",
                (int)ok, (int)ret_last, (int)empty_ret, (int)b_ok,
                std::distance(c.begin(), c.end()));
    return 0;
}
