#include <algorithm>
#include <cstdio>
int main() {
    int a[] = {1,2,3,4,5,6};
    std::printf("eq=%d ne=%d pred=%d\n", (int)std::equal(a, a + 3, a + 3), (int)std::equal(a, a + 3, a + 1), (int)std::equal(a, a + 3, a + 3, [](int x, int y){ return x == y; }));
    return 0;
}
