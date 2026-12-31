#include <map>
#include <cstdio>
int main() {
    std::map<int,int> m;
    std::pair<std::map<int,int>::iterator,bool> r1 = m.emplace(1, 10);
    std::pair<std::map<int,int>::iterator,bool> r2 = m.emplace(1, 99);
    printf("%d %d %d %d\n", (int)r1.second, (int)r2.second, r1.first->second, r2.first->second);
    return 0;
}
