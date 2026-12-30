// std::unordered_multimap::merge (C++17, P0083R3): all elements splice (multimap keeps duplicates)
#include <cstdio>
#include <string>
#include <unordered_map>
int main() {
    std::unordered_multimap<int, std::string> a{{1, "a"}, {2, "b"}};
    std::unordered_multimap<int, std::string> b{{2, "b2"}, {3, "c"}};
    a.merge(b);
    printf("a=%zu b=%zu a2=%zu a3=%zu\n", a.size(), b.size(), a.count(2), a.count(3));
    std::unordered_multimap<int, std::string> c{{9, "z"}};
    a.merge(std::move(c));
    printf("rv a=%zu c=%zu a9=%zu\n", a.size(), c.size(), a.count(9));
    a.merge(a);                        // self no-op
    printf("self a=%zu\n", a.size());
    // keys and mapped values survive the splice intact
    auto r = a.equal_range(2);
    int n = 0; for (auto it = r.first; it != r.second; ++it) ++n;
    printf("eqrange2=%d\n", n);
    return 0;
}
