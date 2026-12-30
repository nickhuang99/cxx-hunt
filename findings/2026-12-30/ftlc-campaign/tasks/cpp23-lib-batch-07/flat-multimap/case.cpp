// flat_multimap (P0429R9) — sorted adaptor allowing duplicate keys
#include <flat_map>
#include <algorithm>
#include <cstdio>
int main() {
    std::flat_multimap<int, int> mm{{1, 10}, {1, 11}, {2, 20}};
    mm.insert({2, 21});
    mm.emplace(1, 12);
    std::printf("size=%zu count1=%zu count2=%zu\n", mm.size(), mm.count(1), mm.count(2));
    auto r = mm.equal_range(1);
    std::printf("equal1:");
    for (auto it = r.first; it != r.second; ++it) std::printf(" %d", it->second);
    std::printf("\nsorted=%d\n", (int)std::is_sorted(mm.keys().begin(), mm.keys().end()));
    return 0;
}
