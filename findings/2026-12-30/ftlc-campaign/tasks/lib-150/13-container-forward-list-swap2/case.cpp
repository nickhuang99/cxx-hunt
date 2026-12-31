#include <forward_list>
#include <utility>
#include <cstdio>
int main() {
    std::forward_list<int> a; a.push_front(1);
    std::forward_list<int> b; b.push_front(2); b.push_front(3);
    std::swap(a, b);
    printf("%d %d %d\n", a.front(), (int)std::distance(a.begin(), a.end()), b.front());
    return 0;
}
