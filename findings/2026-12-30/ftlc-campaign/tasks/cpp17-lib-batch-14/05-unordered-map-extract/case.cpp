// std::unordered_map::extract (C++17, P0083R3). cppreference unordered_map/extract (1)(2) C++17; (3) het is C++23.
#include <unordered_map>
#include <string>
#include <memory>
#include <cstdio>
int main() {
    std::unordered_map<int, std::string> m{{1, "one"}, {2, "two"}, {3, "three"}};
    auto nh = m.extract(2);                             // (2) key overload
    printf("nh=%d k=%d v=%s sz=%zu\n", (int)nh.empty(), nh.key(), nh.mapped().c_str(), m.size());
    nh.key() = 20;                                      // key is mutable through the node handle
    auto r = m.insert(std::move(nh));
    printf("ins=%d pos_k=%d sz=%zu has20=%d\n", (int)r.inserted, r.position->first, m.size(), (int)m.count(20));
    auto none = m.extract(99);                          // missing key -> empty handle
    printf("none=%d\n", (int)none.empty());
    auto it = m.find(1);
    auto nh2 = m.extract(it);                           // (1) const_iterator overload
    printf("nh2_k=%d sz=%zu\n", nh2.key(), m.size());
    // duplicate reinsertion: insert(node) fails, node keeps the element
    std::unordered_map<int, int> d{{5, 50}};
    auto dn = d.extract(5);
    d.emplace(5, 51);
    auto dr = d.insert(std::move(dn));
    printf("dup=%d val=%d node_empty=%d\n", (int)dr.inserted, d.at(5), (int)dr.node.empty());
    return 0;
}
