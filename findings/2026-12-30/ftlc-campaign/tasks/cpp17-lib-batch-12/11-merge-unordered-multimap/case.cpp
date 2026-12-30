// merge (unordered_multimap, page row 2): lvalue / rvalue source, self no-op,
// merge from a map<> of the same key -> only non-duplicate keys move.
#include <cstdio>
#include <string>
#include <unordered_map>
int main() {
    std::unordered_multimap<int, std::string> a{{1, "a"}};
    std::unordered_multimap<int, std::string> b{{1, "b"}, {2, "c"}};
    a.merge(b);                        // multimap destination takes duplicates: 3 -> 0
    printf("a=%zu b=%zu a1=%zu a2=%zu\n", a.size(), b.size(), a.count(1), a.count(2));
    std::unordered_map<int, std::string> u{{100, "hundred"}};
    a.merge(u);                        // unordered_map source: unique keys all move
    printf("after_map a=%zu u=%zu a100=%zu\n", a.size(), u.size(), a.count(100));
    a.merge(a);
    printf("self a=%zu\n", a.size());
    return 0;
}
