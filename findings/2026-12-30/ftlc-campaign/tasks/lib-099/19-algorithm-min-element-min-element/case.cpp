#include <algorithm>
#include <cstdio>
int main() {
    int a[] = {4,2,9,2,7};
    int* m = std::min_element(a, a + 5);
    std::printf("min=%d idx=%d\n", *m, (int)(m - a));
    return 0;
}
