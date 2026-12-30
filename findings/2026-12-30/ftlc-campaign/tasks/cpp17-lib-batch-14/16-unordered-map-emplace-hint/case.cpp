// std::unordered_map::emplace_hint (C++11, page row C++17). cppreference unordered_map/emplace_hint:
// forwards args to pair<const Key,T> ctor; returns iterator to inserted or to the element preventing insertion.
#include <unordered_map>
#include <string>
#include <utility>
#include <cstdio>
struct Stop {};
struct T { int x; explicit T(int v) : x(v) { if (v < 0) throw Stop(); } };
int main() {
    std::unordered_map<int, std::string> m{{1, "a"}};
    auto it = m.emplace_hint(m.begin(), 2, "b");
    auto dup = m.emplace_hint(m.end(), 2, "dup");      // duplicate: returns existing element
    printf("k=%d same=%d sz=%zu v=%s\n", it->first, (int)(it == dup), m.size(), dup->second.c_str());
    std::unordered_map<int, T> tm;
    tm.emplace_hint(tm.begin(), 1, T(1));
    try { tm.emplace_hint(tm.begin(), 2, T(-1)); } catch (Stop&) {}
    printf("after_throw=%zu\n", tm.size());
    std::unordered_map<int, std::pair<int, int>> pm;
    auto p = pm.emplace_hint(pm.begin(), std::piecewise_construct, std::forward_as_tuple(9), std::forward_as_tuple(1, 2));
    printf("pw=%d %d,%d\n", p->first, p->second.first, p->second.second);
    return 0;
}
