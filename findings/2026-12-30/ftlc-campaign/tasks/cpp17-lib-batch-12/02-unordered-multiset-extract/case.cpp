// std::unordered_multiset::extract (C++17, P0083R3)
// cppreference container/unordered_multiset/extract: (1) position, (2) const Key&
#include <cstdio>
#include <string>
#include <unordered_set>
int main() {
    std::unordered_multiset<int> s{1, 1, 2, 3};
    // (2) key overload: removes ONE element with the key (the first such element)
    auto nh = s.extract(1);
    printf("value=%d empty=%d size=%zu count1=%zu\n", nh.value(), (int)nh.empty(), s.size(), s.count(1));
    // node handle owns the element; re-inserting it restores the count
    auto it = s.insert(std::move(nh));
    printf("reinsert=%d size=%zu count1=%zu\n", *it, s.size(), s.count(1));
    // (1) position overload
    auto nh2 = s.extract(s.begin());
    printf("pos_empty=%d size=%zu\n", (int)nh2.empty(), s.size());
    s.insert(std::move(nh2));
    printf("restored=%zu\n", s.size());
    // missing key -> empty node handle, container unchanged
    auto nh3 = s.extract(42);
    printf("miss_empty=%d size=%zu\n", (int)nh3.empty(), s.size());
    // the extracted value survives in the handle and the handle is move-only
    auto nh4 = s.extract(3);
    std::unordered_multiset<int>::node_type moved = std::move(nh4);
    printf("moved=%d src_empty=%d\n", moved.value(), (int)nh4.empty());
    return 0;
}
