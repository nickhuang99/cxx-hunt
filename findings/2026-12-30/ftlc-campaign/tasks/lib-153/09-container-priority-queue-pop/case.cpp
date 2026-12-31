#include <queue>
#include <cstdio>
int main() {
    std::priority_queue<int> q;
    q.push(3); q.push(1); q.push(5);
    q.pop();
    printf("%d %d\n", q.top(), (int)q.size());
    return 0;
}
