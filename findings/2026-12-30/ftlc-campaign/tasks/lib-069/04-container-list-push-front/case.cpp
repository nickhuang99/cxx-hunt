#include <list>
#include <cstdio>
int main() {
    std::list<int> l;
    l.push_front(1);
    l.push_front(2);
    std::printf("sz=%zu first=%d\n", l.size(), l.front());
    return 0;
}
