// std::unordered_multimap::extract (C++17, P0083R3) -- key + position overloads
#include <cstdio>
#include <string>
#include <unordered_map>
int main() {
    std::unordered_multimap<int, std::string> m{{1, "a"}, {1, "b"}, {2, "c"}};
    auto nh = m.extract(1);                       // (2) key overload: ONE element, key 1, mapped "a" or "b" (both valid)
    printf("key=%d mapped_is_1=%d empty=%d size=%zu count1=%zu\n", nh.key(), (int)(nh.mapped() == "a" || nh.mapped() == "b"), (int)nh.empty(), m.size(), m.count(1));
    nh.key() = 5;                                 // mutable key while the handle owns the node
    nh.mapped() = "B";
    auto it = m.insert(std::move(nh));
    printf("ins=%d,%s size=%zu\n", it->first, it->second.c_str(), m.size());
    auto pos = m.find(2);                          // deterministic position
    auto nh2 = m.extract(pos);                    // (1) position overload
    printf("pos_key=%d pos_val=%s size=%zu\n", nh2.key(), nh2.mapped().c_str(), m.size());
    auto nh3 = m.extract(99);                     // missing key -> empty handle
    printf("miss_empty=%d size=%zu\n", (int)nh3.empty(), m.size());
    return 0;
}
