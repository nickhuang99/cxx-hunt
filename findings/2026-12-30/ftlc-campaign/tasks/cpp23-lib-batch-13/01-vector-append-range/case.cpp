// feature: std::vector::append_range (P1206R7, C++23)
// page: container/vector/append_range (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector/append_range.html)
// why: 容器直接吃任意 range（constexpr）；省去手写 insert(end, begin, end)。
// case: vector<int> 追加 std::list<int>、initializer_list；边界：空 range、单元素、已有容量增大
//       + constexpr 求值（append_range 是 constexpr）。
#include <vector>
#include <list>
#include <cstdio>
#include <algorithm>

constexpr int cx_test() {
    std::vector<int> v{1, 2};
    v.append_range(std::vector<int>{5, 6});
    return (int)v.size() * 100 + v.front() * 10 + v.back();
}

int main() {
    std::vector<int> v{1, 2, 3};
    const std::list<int> rg{4, 5, 6};
    v.append_range(rg);
    std::vector<int> empty_src{};
    v.append_range(empty_src);
    v.append_range(std::initializer_list<int>{7, 8});
    std::printf("size=%zu first=%d last=%d sorted=%d\n", v.size(), v.front(), v.back(),
                (int)std::is_sorted(v.begin(), v.end()));
    std::printf("cx=%d\n", cx_test());
    return 0;
}
