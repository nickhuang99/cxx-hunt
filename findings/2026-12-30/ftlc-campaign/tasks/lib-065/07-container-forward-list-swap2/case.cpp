#include <forward_list>
#include <utility>
#include <cstdio>
int main() {
    std::forward_list<int> a, b;
    a.push_front(1); a.push_front(2);
    b.push_front(9);
    using std::swap;
    swap(a, b);
    int sa = 0, sb = 0;
    for (int x : a) ++sa;
    for (int x : b) ++sb;
    std::printf("a=%d/%d b=%d/%d\n", sa, a.front(), sb, b.front());
    return 0;
}
