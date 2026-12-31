#include <flat_set>
#include <cstdio>
int main() {
    std::flat_set<int> s;
    s.insert(3); s.insert(1); s.insert(1);
    printf("%d %d\n", (int)s.size(), *s.begin());
    return 0;
}
