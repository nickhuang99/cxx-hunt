#include <algorithm>
#include <cstdio>
int main() {
    int a[] = {1,2,3,4};
    int b[4];
    int* e = std::copy(a, a + 4, b);
    std::printf("e=%d b=%d%d%d%d\n", (int)(e - b), b[0], b[1], b[2], b[3]);
    return 0;
}
