#include <queue>
#include <cstdio>
int main() {
    std::priority_queue<int> q;
    q.emplace(3); q.emplace(1); q.emplace(7);
    printf("%d %d\n", q.top(), (int)q.size());
    return 0;
}
