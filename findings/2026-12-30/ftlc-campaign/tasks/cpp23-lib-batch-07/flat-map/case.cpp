// flat_map (P0429R9) — sorted unique key adaptor over two contiguous containers
#include <flat_map>
#include <string>
#include <algorithm>
#include <cstdio>
int main() {
    std::flat_map<int, std::string> m{{2, "two"}, {1, "one"}, {3, "three"}};
    m.insert({4, "four"});
    m.try_emplace(2, "dup");
    m.insert_or_assign(1, "ONE");
    auto r = m.insert({2, "x"});
    std::printf("size=%zu inserted=%d at1=%s at4=%s\n", m.size(), (int)r.second,
                m.at(1).c_str(), m.at(4).c_str());
    std::printf("order:");
    for (const auto& kv : m) std::printf(" %d=%s", kv.first, kv.second.c_str());
    std::printf("\nkeys_sorted=%d\n", (int)std::is_sorted(m.keys().begin(), m.keys().end()));
    return 0;
}
