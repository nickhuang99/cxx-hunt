#include <queue>
#include <cstdio>
int main() {
    std::queue<int> q;
    q.emplace(4); q.emplace(5);
    printf("%d %d\n", q.front(), (int)q.size());
    return 0;
}
