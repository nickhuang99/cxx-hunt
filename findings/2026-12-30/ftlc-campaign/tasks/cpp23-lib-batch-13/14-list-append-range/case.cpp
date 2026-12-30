// feature: std::list::append_range (P1206R7, C++23)
// page: container/list/append_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/append_range.html)
// why: 在 end() 追加整个 range（非反转）。
// case: list{0,1,2} append {3,4,5} + 空 range + 从单遍 range 追加
#include <list>
#include <vector>
#include <cstdio>
#include <algorithm>

int main() {
    std::list<int> c{0, 1, 2};
    c.append_range(std::vector<int>{3, 4, 5});
    bool ok1 = std::ranges::equal(c, std::vector{0, 1, 2, 3, 4, 5});
    c.append_range(std::vector<int>{});
    bool ok2 = (c.size() == 6);
    std::printf("ok1=%d ok2=%d back=%d\n", (int)ok1, (int)ok2, c.back());
    return 0;
}
