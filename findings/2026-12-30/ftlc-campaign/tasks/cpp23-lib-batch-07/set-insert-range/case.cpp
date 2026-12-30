// set::insert_range (P1206R7) — range-aware insertion into std::set
#include <set>
#include <vector>
#include <list>
#include <algorithm>
#include <cstdio>
int main() {
    std::set<int> s{1, 4};
    std::vector<int> v{2, 3, 4, 5};             // duplicate 4 must collapse
    s.insert_range(v);
    std::printf("size=%zu order:", s.size());
    for (int x : s) std::printf(" %d", x);
    std::printf("\n");
    std::list<int> l{-1, 0};
    s.insert_range(l);                          // non-contiguous range
    std::printf("after_list=%zu front=%d\n", s.size(), *s.begin());
    return 0;
}
