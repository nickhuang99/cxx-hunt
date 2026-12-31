#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_multiset<int> a, b;
    a.insert(1); a.insert(2); b = a;
    b.insert(3);
    printf("%d %d %d\n", (int)(a == a), (int)(a != b), (int)(a == b));
    return 0;
}
