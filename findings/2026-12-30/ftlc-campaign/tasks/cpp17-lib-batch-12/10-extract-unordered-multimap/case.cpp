// extract (unordered_multimap, page row 2): key + iterator overloads, node handle
// key/mapped accessors, splice between containers without copying the mapped string.
#include <cstdio>
#include <string>
#include <unordered_map>
int main() {
    std::unordered_multimap<int, std::string> m{{1, "a"}, {1, "b"}, {2, "c"}};
    auto nh = m.extract(std::string("x") == "x" ? 1 : 0);   // key overload (2)
    printf("nh=%d,%s empty=%d msize=%zu\n", nh.key(), nh.mapped().c_str(), (int)nh.empty(), m.size());
    std::unordered_multimap<int, std::string> dst{{7, "seven"}};
    auto it = dst.insert(std::move(nh));                   // node inserted into another container
    printf("dst=%zu src=%zu ins=%d,%s\n", dst.size(), m.size(), it->first, it->second.c_str());
    const std::string* p = &dst.find(7)->second;
    auto nh2 = dst.extract(7);                              // remove by key
    printf("ref_alive=%d nh2=%s\n", (int)(p->size() == 5), nh2.mapped().c_str());
    return 0;
}
