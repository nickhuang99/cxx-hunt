#include <list>
#include <cstdio>
int main() {
    std::list<int> l; l.push_front(1); l.push_front(2);
    printf("%d %d\n", l.front(), (int)l.size());
    return 0;
}
