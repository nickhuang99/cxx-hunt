#include <list>
#include <cstdio>
int main() {
    std::list<int> l; l.push_back(2); l.emplace_front(1);
    printf("%d %d %d\n", l.front(), l.back(), (int)l.size());
    return 0;
}
