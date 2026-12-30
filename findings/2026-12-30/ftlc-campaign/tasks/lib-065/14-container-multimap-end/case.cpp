#include <map>
#include <iterator>
#include <cstdio>
int main() {
    std::multimap<int, int> m;
    bool e = m.begin() == m.end();
    m.insert(std::make_pair(1, 2));
    int d = (int)std::distance(m.begin(), m.end());
    const std::multimap<int, int>& cm = m;
    std::printf("empty=%%d d=%%d end_same=%%d\n", (int)e, d, (int)(m.end() == cm.end()));
    return 0;
}
