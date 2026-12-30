// std::unordered_map::merge (C++17, P0083R3). cppreference unordered_map/merge (1)(2).
#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_map<int, int> a{{1, 10}, {2, 20}}, b{{2, 200}, {3, 30}};
    a.merge(b);                                        // key 2 stays in b
    printf("a=%zu b=%zu a2=%d a3=%d b2=%d\n", a.size(), b.size(), a.at(2), a.at(3), b.at(2));
    a.merge(std::move(b));                             // rvalue source
    printf("a2=%zu b2=%zu\n", a.size(), b.size());
    a.merge(a);                                        // self-merge no-op
    printf("self=%zu\n", a.size());
    // source map with a different value_type alias but same key works via same-type container
    std::unordered_map<int, int> c{{4, 40}}, d;
    d.merge(c);
    printf("c=%zu d=%zu d4=%d\n", c.size(), d.size(), d.at(4));
    return 0;
}
