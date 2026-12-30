#include <deque>
#include <cstdio>
int main() {
    std::deque<int> d;
    d.push_front(1);
    d.push_front(2);
    std::printf("sz=%zu front=%d\n", d.size(), d.front());
    return 0;
}
