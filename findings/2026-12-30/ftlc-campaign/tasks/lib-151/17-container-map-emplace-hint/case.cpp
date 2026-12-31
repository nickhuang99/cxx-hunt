#include <map>
#include <cstdio>
int main() {
    std::map<int,int> m;
    m.emplace_hint(m.end(), 2, 20);
    m.emplace_hint(m.begin(), 1, 10);
    std::map<int,int>::iterator it = m.emplace_hint(m.end(), 2, 99);
    printf("%d %d %d %d\n", (int)m.size(), m.begin()->first, it->first, it->second);
    return 0;
}
