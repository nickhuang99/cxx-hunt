// sorted_equivalent_t / sorted_equivalent (P0429R9/P1222R4) — disambiguation tag for sorted input
#include <flat_map>
#include <flat_set>
#include <type_traits>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> keys{1, 2, 2, 3};           // sorted, duplicates allowed
    std::flat_multiset<int> ms(std::sorted_equivalent, keys);
    std::vector<int> v{1, 2, 3};
    std::flat_set<int> s(std::sorted_unique, v);
    std::printf("ms=%zu count2=%zu set=%zu\n", ms.size(), ms.count(2), s.size());
    std::printf("distinct_types=%d tag_types=%d\n",
                (int)!std::is_same_v<std::sorted_equivalent_t, std::sorted_unique_t>,
                (int)(std::is_same_v<decltype(std::sorted_equivalent), const std::sorted_equivalent_t>));
    return 0;
}
