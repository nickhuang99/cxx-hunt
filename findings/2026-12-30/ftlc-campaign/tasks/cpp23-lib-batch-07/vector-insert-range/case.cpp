// vector::insert_range (P1206R7) — cppreference example + returned iterator
#include <vector>
#include <list>
#include <iterator>
#include <algorithm>
#include <cstdio>
int main() {
    auto container = std::vector{1, 2, 3, 4};
    auto pos = std::next(container.begin(), 2);
    const auto rg = std::list{-1, -2, -3};
    auto it = container.insert_range(pos, rg);
    std::printf("ret=%d size=%zu order:", *it, container.size());
    for (int x : container) std::printf(" %d", x);
    std::printf("\n");
    std::vector<int> empty_range;
    auto it2 = container.insert_range(container.begin(), empty_range);
    std::printf("empty_ret_is_begin=%d size=%zu\n", (int)(it2 == container.begin()), container.size());
    return 0;
}
