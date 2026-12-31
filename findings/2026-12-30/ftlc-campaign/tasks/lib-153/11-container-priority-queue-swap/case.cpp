#include <queue>
#include <cstdio>
int main() {
    std::priority_queue<int> a, b;
    a.push(1); b.push(9);
    a.swap(b);
    printf("%d %d\n", a.top(), b.top());
    return 0;
}
