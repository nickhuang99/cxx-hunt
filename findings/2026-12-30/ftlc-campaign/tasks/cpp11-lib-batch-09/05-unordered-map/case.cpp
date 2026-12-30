// std::unordered_map (C++11, container/unordered map)
#include <unordered_map>
#include <cstdio>
#include <string>
int main() {
    std::unordered_map<std::string,int> m;
    m["a"] = 1;
    m.insert({"b", 2});
    m.emplace("c", 3);
    printf("size=%zu a=%d at_b=%d\n", m.size(), m["a"], m.at("b"));
    printf("missing=%d a=%d\n", (int)(m.find("z") == m.end()), m["a"]);
    auto p = m.insert({"b", 99});           // duplicate key: insert fails, value unchanged
    printf("dup_ok=%d b=%d\n", (int)p.second, m["b"]);
    for (auto it = m.begin(); it != m.end(); )
        if (it->first == "c") it = m.erase(it); else ++it;
    printf("after_iter_erase size=%zu has_c=%zu\n", m.size(), m.count("c"));
    m.reserve(32);
    printf("load_ok=%d\n", (int)(m.load_factor() <= m.max_load_factor()));
    return 0;
}
