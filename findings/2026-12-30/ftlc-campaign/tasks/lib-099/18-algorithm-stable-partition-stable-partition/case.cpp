#include <algorithm>
#include <cstdio>
int main() {
    int a[] = {5,2,7,1,8,3};
    int* p = std::stable_partition(a, a + 6, [](int x){ return x % 2 == 0; });
    std::printf("n=%d", (int)(p - a));
    for (int* i = a; i < a + 6; ++i) std::printf(" %d", *i);
    std::printf("\n");
    return 0;
}
