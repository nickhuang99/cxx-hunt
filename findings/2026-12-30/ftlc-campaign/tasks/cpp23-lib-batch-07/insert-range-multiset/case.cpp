// insert_range (multiset, P1206R7) — cppreference example: initializer_list range with duplicates
#include <set>
#include <vector>
#include <cstdio>
int main() {
    std::multiset<int> c{1, 3, 2, 4};
    const auto rg = {-1, 3, -2, 3};
    c.insert_range(rg);
    std::printf("size=%zu order:", c.size());
    for (int x : c) std::printf(" %d", x);
    std::printf("\n");
    std::vector<int> src{0, 0};
    c.insert_range(src);
    std::printf("zeros=%zu\n", c.count(0));
    return 0;
}
