#include <unordered_set>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_multiset<int> a, b;
    a.insert(1); b.insert(2);
    std::swap(a, b);
    printf("%d %d\n", (int)a.count(2), (int)b.count(1));
    return 0;
}
