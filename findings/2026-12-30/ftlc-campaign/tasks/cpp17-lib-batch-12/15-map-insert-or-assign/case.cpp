// std::map::insert_or_assign (C++17, N4279 / P0179R... actually P1095? -> cppreference)
// cppreference container/map/insert_or_assign: overloads (1) const Key& (2) Key&& (4)(5) hint; (3)(6) are C++26
#include <cstdio>
#include <map>
#include <string>
#include <memory>
#include <type_traits>
int main() {
    std::map<int, std::string> m;
    auto r1 = m.insert_or_assign(1, "one");                    // (1) inserts -> true
    auto r2 = m.insert_or_assign(1, "ONE");                    // (1) assigns -> false
    static_assert(std::is_same_v<decltype(r1), std::pair<std::map<int, std::string>::iterator, bool>>);
    auto i = m.insert_or_assign(m.begin(), 1, "TWO");          // (4) hint, existing key: assigns
    static_assert(std::is_same_v<decltype(i), std::map<int, std::string>::iterator>);
    auto i2 = m.insert_or_assign(m.end(), 2, "two");           // (5) hint, new key
    printf("r1=%d r2=%d i=%s i2=%s m2=%s size=%zu\n", r1.second, r2.second, i->second.c_str(), i2->second.c_str(), m[2].c_str(), m.size());
    // key rvalue overload: the moved-from key is intact for lookup (the container copies/moves it)
    std::map<std::string, int> s;
    std::string k = "key";
    auto r3 = s.insert_or_assign(k, 1);                        // lvalue overload copies
    auto r4 = s.insert_or_assign(std::move(k), 2);             // rvalue overload moves
    printf("s1=%d s2=%d sval=%d k=[%s]\n", r3.second, r4.second, s["key"], k.c_str());
    // move-only mapped value
    std::map<int, std::unique_ptr<int>> mo;
    auto a1 = mo.insert_or_assign(1, std::make_unique<int>(7));
    auto a2 = mo.insert_or_assign(1, std::make_unique<int>(8));
    printf("mo %d %d %d %zu\n", a1.second, a2.second, *mo[1], mo.size());
    return 0;
}
