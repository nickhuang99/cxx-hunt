#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_multiset<int> a, b;
    a.insert(1); a.insert(1); a.insert(2);
    b.insert(2); b.insert(1);
    b.insert(1);
    bool eq = (a == b);
    std::unordered_multiset<int> c;
    c.insert(1); c.insert(2); c.insert(2);
    std::printf("eq=%d ne=%d\n", (int)eq, (int)(a != c));
    return 0;
}
