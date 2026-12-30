// insert_range (set, P1206R7) — cppreference example shape, void return, duplicate keys collapse
#include <set>
#include <cstdio>
int main() {
    std::set<int> container{1, 3, 2, 4};
    const auto rg = {-1, 3, -2};
    container.insert_range(rg);                 // initializer_list is a range
    std::printf("size=%zu order:", container.size());
    for (int x : container) std::printf(" %d", x);
    std::printf("\n");
    std::set<int> empty;
    empty.insert_range(rg);
    std::printf("empty_to=%zu back=%d\n", empty.size(), *empty.rbegin());
    return 0;
}
