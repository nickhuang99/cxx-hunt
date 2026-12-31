#include <set>
#include <cstdio>
int main() {
    std::multiset<int> s;
    s.emplace_hint(s.end(), 2);
    s.emplace_hint(s.begin(), 1);
    s.emplace_hint(s.end(), 2);
    printf("%d %d\n", (int)s.size(), (int)s.count(2));
    return 0;
}
