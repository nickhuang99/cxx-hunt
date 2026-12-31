#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d; d.push_back(1); d.push_back(3);
    std::deque<int>::iterator it = d.emplace(d.begin() + 1, 2);
    printf("%d %d %d %d\n", d[0], d[1], d[2], *it);
    return 0;
}
