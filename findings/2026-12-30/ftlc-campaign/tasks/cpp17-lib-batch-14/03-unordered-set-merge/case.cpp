// std::unordered_set::merge (C++17, P0083R3). cppreference unordered_set/merge: (1),(2) same key_type only.
#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_set<int> a{1, 2, 3}, b{3, 4, 5};
    a.merge(b);                                        // duplicates stay in source
    printf("a=%zu b=%zu has=%d,%d,%d\n", a.size(), b.size(), (int)a.count(1), (int)a.count(4), (int)b.count(3));
    a.merge(std::move(b));                             // rvalue source
    printf("a2=%zu b2=%zu\n", a.size(), b.size());
    a.merge(a);                                        // self-merge is a no-op
    printf("self=%zu\n", a.size());
    // node handle moved between sets, contents really transfer
    std::unordered_set<int> c{7}, d;
    d.merge(c);
    printf("c=%zu d=%zu d7=%d\n", c.size(), d.size(), (int)d.count(7));
    return 0;
}
