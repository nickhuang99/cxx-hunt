#include <set>
#include <cstdio>
int main() {
    std::multiset<int> m;
    m.insert(1); m.insert(1); m.insert(2);
    std::printf("sz=%zu count=%zu lb=%d\n", m.size(), m.count(1), *m.lower_bound(2));
    m.erase(m.begin(), m.find(2));
    std::printf("after=%zu first=%d\n", m.size(), *m.begin());
    return 0;
}
