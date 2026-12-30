#include <algorithm>
#include <cstdio>
int main() {
    int a[] = {5,1,4,2,3};
    int* p = std::partition(a, a + 5, [](int x){ return x < 3; });
    std::printf("n=%d\n", (int)(p - a));
    for (int* i = a; i < p; ++i) std::printf("%d ", *i);
    std::printf("\n");
    return 0;
}
