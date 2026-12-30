#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_set<int> a, b;
    a.insert(1); a.insert(2); a.insert(3);
    b.insert(3); b.insert(2); b.insert(1);
    bool eq = a == b;
    b.erase(1);
    std::printf("eq=%d ne=%d\n", (int)eq, (int)(a != b));
    return 0;
}
