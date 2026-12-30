// std::swap(std::flat_multimap) (P0429R9) — member swap + ADL swap
#include <flat_map>
#include <cstdio>
int main() {
    std::flat_multimap<int, int> a{{1, 1}, {2, 2}};
    std::flat_multimap<int, int> b{{9, 9}};
    a.swap(b);
    std::printf("after_member a=%zu a0=%d b=%zu b0=%d\n", a.size(), a.begin()->first, b.size(), b.begin()->first);
    std::swap(a, b);
    std::printf("after_std a=%zu a0=%d b=%zu\n", a.size(), a.begin()->first, b.size());
    return 0;
}
