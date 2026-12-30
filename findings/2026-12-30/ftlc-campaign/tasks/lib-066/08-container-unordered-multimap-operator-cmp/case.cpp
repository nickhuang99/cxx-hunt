#include <unordered_map>
#include <string>
#include <cstdio>
int main() {
    std::unordered_multimap<std::string, int> a, b;
    a.insert(std::make_pair(std::string("k"), 1));
    a.insert(std::make_pair(std::string("k"), 2));
    b.insert(std::make_pair(std::string("k"), 2));
    b.insert(std::make_pair(std::string("k"), 1));
    std::unordered_multimap<std::string, int> c;
    c.insert(std::make_pair(std::string("k"), 1));
    std::printf("eq=%d ne=%d\n", (int)(a == b), (int)(a != c));
    return 0;
}
