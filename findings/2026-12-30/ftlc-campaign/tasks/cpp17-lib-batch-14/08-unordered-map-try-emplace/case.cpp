// std::unordered_map::try_emplace (C++17, P0134R0/N4279). cppreference unordered_map/try_emplace (1),(2) C++17, (3),(4) hint.
#include <unordered_map>
#include <string>
#include <memory>
#include <cstdio>
static int ctor = 0;
struct C { int v; C(int a, int b) : v(a + b) { ctor++; } };
int main() {
    std::unordered_map<int, C> cm;
    auto c1 = cm.try_emplace(1, 2, 3);                 // multi-arg ctor
    auto c2 = cm.try_emplace(1, 4, 5);                 // key exists: value NOT constructed
    auto c3 = cm.try_emplace(cm.begin(), 2, 7, 8);     // hint overload
    printf("ctor=%d c1=%d c2=%d c3=%d,%d sz=%zu\n", ctor, c1.first->second.v, c2.first->second.v, c3->first, c3->second.v, cm.size());
    // move-only mapped, key not moved when the key already exists
    std::unordered_map<std::string, std::unique_ptr<int>> m;
    auto r1 = m.try_emplace("a", std::make_unique<int>(5));
    std::string k = "a";
    auto r2 = m.try_emplace(std::move(k), std::make_unique<int>(9));
    printf("r1=%d,%d r2=%d,%d sz=%zu kmoved=%d\n", (int)r1.second, *r1.first->second, (int)r2.second, *r2.first->second, m.size(), (int)k.empty());
    // mapped_type default-constructible path: try_emplace(k) with no args
    std::unordered_map<int, std::string> sm;
    sm.try_emplace(7);
    printf("sm=%zu empty=%d\n", sm.size(), (int)sm.at(7).empty());
    return 0;
}
