#include <list>
#include <cstdio>
int main() {
    std::list<int> l;
    l.push_back(1);
    std::list<int>::iterator it = l.begin();
    l.push_back(2);
    std::printf("sz=%zu first=%d back=%d\n", l.size(), *it, l.back());
    return 0;
}
