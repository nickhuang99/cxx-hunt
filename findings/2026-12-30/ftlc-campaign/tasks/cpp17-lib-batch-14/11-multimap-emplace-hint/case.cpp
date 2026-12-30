// std::multimap::emplace_hint (C++11, page row C++17). cppreference multimap/emplace_hint:
// constructs value_type(pair<const Key,T>) in place before hint; returns iterator; strong exception guarantee.
#include <map>
#include <string>
#include <memory>
#include <cstdio>
struct Stop {};
struct T { int x; explicit T(int v) : x(v) { if (v < 0) throw Stop(); } };
int main() {
    std::multimap<int, std::string> m{{1, "a"}, {3, "c"}};
    auto i0 = m.emplace_hint(m.begin(), 0, "z");
    auto i2 = m.emplace_hint(m.end(), 2, "b");
    auto i1 = m.emplace_hint(i2, 1, "y");              // duplicate key allowed in multimap
    printf("k=%d,%d,%d sz=%zu v=%s,%s\n", i0->first, i2->first, i1->first, m.size(), i0->second.c_str(), i2->second.c_str());
    std::multimap<int, T> tm;
    tm.emplace_hint(tm.end(), 1, T(1));
    try { tm.emplace_hint(tm.begin(), -1, T(-1)); } catch (Stop&) {}
    printf("after_throw=%zu\n", tm.size());
    std::multimap<int, std::unique_ptr<int>> mm;
    mm.emplace_hint(mm.end(), 5, std::make_unique<int>(7));
    printf("mo=%d\n", *mm.begin()->second);
    return 0;
}
