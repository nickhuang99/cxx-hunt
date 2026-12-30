#include <list>
#include <cstdio>
int main() {
    std::list<int> l;
    l.push_back(1); l.push_back(2); l.push_back(3);
    std::list<int>::reverse_iterator r = l.rbegin();
    int first = *r;
    ++r;
    int second = *r;
    const std::list<int>& cl = l;
    std::list<int>::const_reverse_iterator cr = cl.crbegin();
    std::printf("first=%d second=%d cr=%d\n", first, second, *cr);
    return 0;
}
