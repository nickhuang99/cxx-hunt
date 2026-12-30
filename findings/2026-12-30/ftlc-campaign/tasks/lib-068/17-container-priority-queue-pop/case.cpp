#include <queue>
#include <cstdio>
int main() {
    std::priority_queue<int> q;
    q.push(3); q.push(1); q.push(4);
    int a = q.top();
    q.pop();
    int b = q.top();
    std::printf("a=%d b=%d sz=%zu\n", a, b, q.size());
    return 0;
}
