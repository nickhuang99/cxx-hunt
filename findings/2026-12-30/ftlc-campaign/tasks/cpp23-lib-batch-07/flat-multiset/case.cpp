// flat_multiset (P1222R4) — sorted contiguous adaptor allowing duplicates
#include <flat_set>
#include <algorithm>
#include <cstdio>
int main() {
    std::flat_multiset<int> ms{3, 1, 2, 1, 1};
    ms.insert(2);
    std::printf("size=%zu count1=%zu count2=%zu sorted=%d\n", ms.size(), ms.count(1), ms.count(2),
                (int)std::is_sorted(ms.begin(), ms.end()));
    auto r = ms.equal_range(2);
    long d = 0; for (auto it = r.first; it != r.second; ++it) ++d;
    std::printf("equal_range2=%ld front=%d back=%d\n", d, *ms.begin(), *ms.rbegin());
    return 0;
}
