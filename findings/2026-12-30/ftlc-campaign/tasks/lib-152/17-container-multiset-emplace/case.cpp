#include <set>
#include <cstdio>
int main() {
    std::multiset<int> s;
    s.emplace(3); s.emplace(1); s.emplace(1);
    printf("%d %d %d\n", (int)s.size(), (int)s.count(1), *s.begin());
    return 0;
}
