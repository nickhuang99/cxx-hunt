// erase_if(std::flat_multimap) (P0429R9) — predicate erase returns count
#include <flat_map>
#include <cstdio>
int main() {
    std::flat_multimap<int, int> mm{{1, 10}, {1, 11}, {2, 20}, {3, 30}, {4, 40}};
    std::size_t n = std::erase_if(mm, [](const auto& p) { return p.first % 2 == 0; });
    std::printf("erased=%zu size=%zu\n", n, mm.size());
    std::printf("order:");
    for (auto it = mm.begin(); it != mm.end(); ++it) std::printf(" %d:%d", it->first, it->second);
    std::printf("\n");
    std::size_t n2 = std::erase_if(mm, [](const auto&) { return false; });
    std::printf("erased_none=%zu size=%zu\n", n2, mm.size());
    return 0;
}
