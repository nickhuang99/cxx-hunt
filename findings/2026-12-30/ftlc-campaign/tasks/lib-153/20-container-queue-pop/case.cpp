#include <queue>
#include <cstdio>
int main() {
    std::queue<int> q;
    q.push(1); q.push(2);
    q.pop();
    printf("%d %d\n", q.front(), (int)q.size());
    return 0;
}
