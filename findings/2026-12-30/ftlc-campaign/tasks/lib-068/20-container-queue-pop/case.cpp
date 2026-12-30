#include <queue>
#include <cstdio>
int main() {
    std::queue<int> q;
    q.push(1); q.push(2);
    q.pop();
    std::printf("front=%d sz=%zu\n", q.front(), q.size());
    return 0;
}
