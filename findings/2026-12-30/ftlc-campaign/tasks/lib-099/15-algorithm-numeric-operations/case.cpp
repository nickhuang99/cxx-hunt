#include <algorithm>
#include <numeric>
#include <cstdio>
int main() {
    int a[5];
    std::iota(a, a + 5, 10);
    std::printf("a=%d%d%d%d%d sum=%d\n", a[0], a[1], a[2], a[3], a[4], std::accumulate(a, a + 5, 0));
    return 0;
}
