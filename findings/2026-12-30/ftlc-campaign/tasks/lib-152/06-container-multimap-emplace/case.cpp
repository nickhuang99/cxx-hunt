#include <map>
#include <cstdio>
int main() {
    std::multimap<int,int> m;
    m.emplace(1, 10); m.emplace(1, 11); m.emplace(2, 20);
    printf("%d %d\n", (int)m.size(), (int)m.count(1));
    return 0;
}
