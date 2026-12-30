// multiset::insert_range (P1206R7) — duplicates preserved
#include <set>
#include <vector>
#include <cstdio>
int main() {
    std::multiset<int> ms{1, 3};
    std::vector<int> v{3, 2, 3, 1};
    ms.insert_range(v);
    std::printf("size=%zu c1=%zu c3=%zu order:", ms.size(), ms.count(1), ms.count(3));
    for (int x : ms) std::printf(" %d", x);
    std::printf("\n");
    return 0;
}
