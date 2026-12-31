#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_multimap<int> a, b;
    a.insert(1); a.insert(2); b = a;
    b.insert(3);
    printf("%d %d %d\n", (int)(a == a), (int)(a != b), (int)(a == b));
    return 0;
}
