#include <queue>
#include <cstdio>
int main() {
    std::queue<int> a, b;
    a.push(1); b.push(9);
    std::swap(a, b);
    printf("%d %d\n", a.front(), b.front());
    return 0;
}
