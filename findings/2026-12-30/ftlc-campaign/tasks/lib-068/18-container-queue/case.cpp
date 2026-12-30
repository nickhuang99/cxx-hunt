#include <queue>
#include <deque>
#include <cstdio>
int main() {
    std::queue<int> q(std::deque<int>(2, 4));
    q.push(5);
    q.pop();
    std::queue<int> r;
    r.push(4);
    std::printf("sz=%zu front=%d back=%d eq=%d\n", q.size(), q.front(), q.back(), (int)(q == r));
    return 0;
}
