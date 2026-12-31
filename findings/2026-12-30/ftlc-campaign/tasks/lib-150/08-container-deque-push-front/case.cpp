#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d; d.push_front(1); d.push_front(2);
    printf("%d %d\n", d.front(), (int)d.size());
    return 0;
}
