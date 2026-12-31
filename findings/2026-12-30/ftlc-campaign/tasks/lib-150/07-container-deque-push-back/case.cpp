#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d; d.push_back(1); d.push_back(2);
    printf("%d %d\n", d.back(), (int)d.size());
    return 0;
}
