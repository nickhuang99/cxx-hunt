#include <list>
#include <type_traits>
#include <cstdio>
int main() {
    std::list<int> l;
    l.push_back(1); l.push_back(2); l.push_back(3);
    const std::list<int>& cl = l;
    std::list<int>::const_iterator cb = cl.begin();
    std::list<int>::iterator b = l.begin();
    bool same = std::is_same<std::list<int>::const_iterator, decltype(cl.begin())>::value;
    int d = 0;
    for (std::list<int>::iterator it = b; it != l.end(); ++it) ++d;
    *b = 7;
    std::printf("d=%d first=%d cfirst=%d same=%d\n", d, l.front(), *cb, (int)same);
    return 0;
}
