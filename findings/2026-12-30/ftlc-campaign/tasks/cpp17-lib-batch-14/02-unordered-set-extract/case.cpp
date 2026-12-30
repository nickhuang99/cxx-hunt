// std::unordered_set::extract (C++17, P0083R3). cppreference unordered_set/extract: (1) extract(const_iterator)
// (2) extract(const key_type&) (since C++17); (3) template<class K> extract(K&&) is C++23 (P2077R3).
#include <unordered_set>
#include <string>
#include <memory>
#include <cstdio>
int main() {
    std::unordered_set<std::string> s{"alpha", "beta", "gamma"};
    auto nh = s.extract("beta");                       // (2) key overload
    nh.value() = "beta2";                              // node key is mutable
    auto r = s.insert(std::move(nh));
    printf("re=%d sz=%zu has=%d\n", (int)r.inserted, s.size(), (int)s.count("beta2"));
    auto none = s.extract("zzz");                      // missing key -> empty node
    printf("none=%d sz=%zu\n", (int)none.empty(), s.size());
    auto it = s.find("alpha");
    auto nh2 = s.extract(it);                          // (1) const_iterator overload
    printf("nh2=%d empty=%d sz=%zu\n", (int)nh2.empty(), (int)nh2.empty(), s.size());
    // move-only node_type and reinsertion into another set
    std::unordered_set<int> a{1, 2}, b{9};
    auto n = a.extract(2);
    b.insert(std::move(n));
    printf("a=%zu b=%zu b2=%d\n", a.size(), b.size(), (int)b.count(2));
    return 0;
}
