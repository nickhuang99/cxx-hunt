#include <numeric>
#include <cstdio>
int main() {
    int a[] = {1,2,3,4};
    int s = std::accumulate(a, a + 4, 0);
    std::printf("sum=%d prod=%d\n", s, std::accumulate(a, a + 2, 1, [](int x, int y){ return x * y; }));
    return 0;
}
