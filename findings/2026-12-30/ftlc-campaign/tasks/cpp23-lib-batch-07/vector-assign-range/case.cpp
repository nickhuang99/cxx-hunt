// vector::assign_range (P1206R7) — cppreference example + replacement semantics
#include <vector>
#include <list>
#include <algorithm>
#include <cstdio>
int main() {
    const auto source = std::list{2, 7, 1};
    auto destination = std::vector{3, 1, 4};
    destination.assign_range(source);
    std::printf("equal=%d size=%zu order:", (int)std::ranges::equal(source, destination), destination.size());
    for (int x : destination) std::printf(" %d", x);
    std::printf("\n");
    std::vector<int> empty;
    empty.assign_range(destination);
    std::printf("copied=%zu\n", empty.size());
    return 0;
}
