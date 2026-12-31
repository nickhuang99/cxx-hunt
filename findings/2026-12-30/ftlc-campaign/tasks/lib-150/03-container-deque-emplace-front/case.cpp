#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d; d.push_back(2);
    d.emplace_front(1);
    printf("%d %d %d\n", d.front(), d.back(), (int)d.size());
    return 0;
}
