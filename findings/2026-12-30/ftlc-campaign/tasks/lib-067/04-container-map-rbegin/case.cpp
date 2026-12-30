#include <map>
#include <cstdio>
int main() {
    std::map<int, int> m;
    m.insert(std::make_pair(1, 10)); m.insert(std::make_pair(3, 30)); m.insert(std::make_pair(2, 20));
    std::map<int, int>::reverse_iterator r = m.rbegin();
    int k1 = r->first;
    ++r;
    int k2 = r->first;
    const std::map<int, int>& cm = m;
    std::printf("k1=%%d k2=%%d cr=%%d\n", k1, k2, cm.rbegin()->first);
    return 0;
}
