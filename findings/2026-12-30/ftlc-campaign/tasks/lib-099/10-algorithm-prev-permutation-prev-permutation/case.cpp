#include <algorithm>
#include <cstdio>
int main() {
    int a[] = {1,3,2};
    bool r1 = std::prev_permutation(a, a + 3);
    std::printf("r=%d a=%d%d%d\n", (int)r1, a[0], a[1], a[2]);
    bool r2 = std::prev_permutation(a, a + 3);
    std::printf("r2=%d\n", (int)r2);
    return 0;
}
