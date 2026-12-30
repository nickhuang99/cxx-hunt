#include <list>
#include <type_traits>
#include <cstdio>
int main() {
    std::list<int> l;
    const std::list<int>& cl = l;
    bool e = (l.begin() == l.end()) && (cl.begin() == cl.end());
    l.push_back(5);
    int d = (int)std::distance(l.begin(), l.end());
    bool same = std::is_same<decltype(l.cend()), std::list<int>::const_iterator>::value;
    std::printf("empty_eq=%d d=%d same=%d\n", (int)e, d, (int)same);
    return 0;
}
