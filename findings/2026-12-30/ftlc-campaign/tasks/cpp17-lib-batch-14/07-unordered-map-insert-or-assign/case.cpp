// std::unordered_map::insert_or_assign (C++17, P0458R2/N4279). cppreference unordered_map/insert_or_assign (1),(2) C++17,
// (3),(4) hint overloads, (5)+(6) heterogeneous key are C++26 (P2836R1/P2363). Returns pair<iterator,bool> / iterator.
#include <unordered_map>
#include <string>
#include <memory>
#include <cstdio>
int main() {
    std::unordered_map<std::string, int> m{{"a", 1}};
    auto r1 = m.insert_or_assign("a", 10);              // assigns (false)
    auto r2 = m.insert_or_assign("b", 20);              // inserts (true)
    printf("r1=%d,%d r2=%d,%d sz=%zu\n", (int)r1.second, r1.first->second, (int)r2.second, r2.first->second, m.size());
    std::string k = "c";
    auto r3 = m.insert_or_assign(std::move(k), 30);     // rvalue key overload
    printf("r3=%d,%d kmoved=%d\n", (int)r3.second, r3.first->second, (int)k.empty());
    auto r4 = m.insert_or_assign(m.begin(), "a", 11);   // hint overload (3)
    printf("r4=%d,%d sz=%zu\n", r4->first == "a", r4->second, m.size());
    // mapped_type not default-constructible / move-only
    std::unordered_map<int, std::unique_ptr<int>> mo;
    mo.insert_or_assign(1, std::make_unique<int>(5));
    mo.insert_or_assign(1, std::make_unique<int>(6));
    printf("mo=%d\n", *mo.at(1));
    return 0;
}
