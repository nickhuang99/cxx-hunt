// flat_set (P1222R4) — sorted contiguous adaptor, unique keys
#include <flat_set>
#include <vector>
#include <algorithm>
#include <cstdio>
int main() {
    std::flat_set<int> s{3, 1, 2, 3};          // duplicates collapsed
    s.insert(5); s.insert(0);
    auto r = s.insert(4);
    std::printf("size=%zu sorted=%d inserted=%d has4=%d\n", s.size(),
                (int)std::is_sorted(s.begin(), s.end()), (int)r.second, (int)s.contains(4));
    std::flat_set<int> t{1, 2};
    std::printf("lt=%d first=%d last=%d\n", (int)(t < s), *t.begin(), *s.rbegin());
    auto e = std::move(t).extract();          // rvalue extract
    std::printf("extracted=%zu empty=%d\n", e.size(), (int)t.empty());
    return 0;
}
