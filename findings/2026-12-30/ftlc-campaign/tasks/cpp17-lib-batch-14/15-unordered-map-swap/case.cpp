// std::unordered_map::swap (since C++11; noexcept since C++17). cppreference unordered_map/swap:
// all iterators and references remain valid (they follow the element into the other container), Hash/KeyEqual swapped, O(1).
#include <unordered_map>
#include <cstdio>
struct H { int id; std::size_t operator()(int x) const { return (std::size_t)x; } };
int main() {
    std::unordered_map<int, int, H> a(0, H{1}), b(0, H{2});
    a.emplace(1, 10); b.emplace(2, 20);
    auto it = a.find(1);
    a.swap(b);
    printf("a=%zu b=%zu a2=%d b1=%d it=%d\n", a.size(), b.size(), a.at(2), b.at(1), it->second);
    printf("hash=%d,%d\n", a.hash_function().id, b.hash_function().id);
    std::unordered_map<int, int> x{{1, 1}}, y{{2, 2}};
    static_assert(noexcept(x.swap(y)));
    using std::swap; swap(x, y);
    printf("x=%zu y=%zu\n", x.size(), y.size());
    return 0;
}
