// std::multimap::swap (since C++11; noexcept since C++17). cppreference multimap/swap:
// iterators/references remain valid (now refer into the other container), Compare is swapped, O(1).
#include <map>
#include <cstdio>
struct Cmp { int id; bool operator()(int a, int b) const { return a < b; } };
int main() {
    std::multimap<int, int> a{{1, 10}, {2, 20}}, b{{3, 30}};
    auto ia = a.find(1);
    a.swap(b);                                         // member swap
    printf("a=%zu b=%zu a3=%d b1=%d ia=%d\n", a.size(), b.size(), a.find(3)->second, b.find(1)->second, ia->second);
    static_assert(noexcept(a.swap(b)));
    std::multimap<int, int, Cmp> m1(Cmp{1}), m2(Cmp{2});
    m1.emplace(1, 1); m2.emplace(2, 2);
    m1.swap(m2);
    printf("cmp=%d,%d sz=%zu,%zu\n", m1.key_comp().id, m2.key_comp().id, m1.size(), m2.size());
    using std::swap; swap(a, b);                       // std::swap specialization
    printf("after=%zu,%zu\n", a.size(), b.size());
    return 0;
}
