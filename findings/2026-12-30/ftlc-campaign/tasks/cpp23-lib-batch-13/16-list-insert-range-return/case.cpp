// feature: list::insert_range 返回值/边界（返回首插入元素迭代器；空 range 返回 pos）+ 插入不失效迭代器
// page: container/list/insert_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/list/insert_range.html)
// why: 规范保证不使任何迭代器/引用失效，且返回指向第一个插入元素的迭代器。
// case: ① 返回的迭代器指向首元素 ② 既有迭代器仍有效且值不变 ③ 在 begin()/end() 插入 ④ 空 range
#include <list>
#include <vector>
#include <cstdio>
#include <iterator>

int main() {
    std::list<int> c{10, 20, 30};
    auto mid = std::next(c.begin());          // 指向 20
    auto ret = c.insert_range(mid, std::vector<int>{1, 2});
    bool ret_ok = (*ret == 1);
    bool stable = (*mid == 20);
    auto ret_begin = c.insert_range(c.begin(), std::vector<int>{0});
    bool b_ok = (*ret_begin == 0) && (c.front() == 0);
    auto ret_end = c.insert_range(c.end(), std::vector<int>{40});
    bool e_ok = (*ret_end == 40) && (c.back() == 40);
    auto p_ret = std::next(c.begin(), 2);   // 指到 1
    auto ret_empty = c.insert_range(p_ret, std::vector<int>{});
    bool empty_ret_pos = (ret_empty == p_ret) && (*ret_empty == 1);
    std::printf("ret_ok=%d stable=%d b_ok=%d e_ok=%d empty_ret_pos=%d size=%zu\n",
                (int)ret_ok, (int)stable, (int)b_ok, (int)e_ok, (int)empty_ret_pos, c.size());
    std::printf("seq:");
    for (int x : c) std::printf(" %d", x);
    std::printf("\n");
    return 0;
}
