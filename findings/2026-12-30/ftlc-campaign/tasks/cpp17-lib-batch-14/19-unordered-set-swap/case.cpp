// std::unordered_set::swap (since C++11; noexcept since C++17). cppreference unordered_set/swap.
#include <unordered_set>
#include <cstdio>
struct H { int id; std::size_t operator()(int x) const { return (std::size_t)x; } };
int main() {
    std::unordered_set<int, H> a(0, H{1}), b(0, H{2});
    a.insert(1); b.insert(2);
    auto it = a.find(1);
    a.swap(b);
    printf("a=%zu b=%zu a2=%d b1=%d it=%d\n", a.size(), b.size(), (int)a.count(2), (int)b.count(1), *it);
    printf("hash=%d,%d\n", a.hash_function().id, b.hash_function().id);
    static_assert(noexcept(a.swap(b)));
    using std::swap; swap(a, b);
    printf("after=%zu,%zu\n", a.size(), b.size());
    return 0;
}
