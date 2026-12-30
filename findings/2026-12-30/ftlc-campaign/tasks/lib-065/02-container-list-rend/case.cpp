#include <list>
#include <cstdio>
int main() {
    std::list<int> l;
    l.push_back(1); l.push_back(2); l.push_back(3);
    int s = 0;
    for (std::list<int>::reverse_iterator it = l.rbegin(); it != l.rend(); ++it) s = s * 10 + *it;
    const std::list<int>& cl = l;
    std::printf("s=%d d=%ld\n", s, (long)std::distance(cl.rbegin(), cl.rend()));
    return 0;
}
