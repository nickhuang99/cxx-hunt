#include <queue>
#include <cstdio>
int main() {
    std::queue<int> a, b; a.push(1); b = a;
    printf("%d %d %d\n", (int)(a == b), (int)(a != b), (int)(a < b));
    return 0;
}
