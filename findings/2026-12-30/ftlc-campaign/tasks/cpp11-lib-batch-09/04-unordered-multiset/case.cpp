// std::unordered_multiset (C++11, container/unordered multiset)
#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_multiset<int> ms = {1, 1, 2, 3, 1};
    printf("size=%zu count1=%zu count2=%zu\n", ms.size(), ms.count(1), ms.count(2));
    auto r = ms.equal_range(1);
    int k = 0;
    for (auto i = r.first; i != r.second; ++i) ++k;
    printf("equal_range_count=%d\n", k);
    auto ne = ms.erase(1);
    printf("erase1=%zu size=%zu count1=%zu\n", ne, ms.size(), ms.count(1));
    ms.insert(9); ms.insert(9);
    printf("size=%zu count9=%zu\n", ms.size(), ms.count(9));
    auto it = ms.find(2);
    ms.erase(it);
    printf("after_pos_erase size=%zu count2=%zu\n", ms.size(), ms.count(2));
    return 0;
}
