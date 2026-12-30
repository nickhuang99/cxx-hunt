// std::unordered_multimap (C++11, container/unordered multimap)
#include <unordered_map>
#include <cstdio>
#include <string>
int main() {
    std::unordered_multimap<std::string,int> m;
    m.insert({"k", 1});
    m.insert({"k", 2});
    m.emplace("k", 3);
    m.insert({{"x", 7}, {"y", 8}});
    printf("size=%zu count_k=%zu count_missing=%zu\n", m.size(), m.count("k"), m.count("zz"));
    auto r = m.equal_range("k");
    int sum = 0;
    for (auto i = r.first; i != r.second; ++i) sum += i->second;
    printf("sum_k=%d\n", sum);
    auto it = m.find("x");
    m.erase(it);
    printf("after_erase size=%zu has_x=%zu\n", m.size(), m.count("x"));
    return 0;
}
