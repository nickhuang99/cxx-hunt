#include <list>
#include <cstdio>
int main() {
    std::list<int> l; l.push_back(1); l.push_back(2);
    printf("%d %d\n", l.back(), (int)l.size());
    return 0;
}
