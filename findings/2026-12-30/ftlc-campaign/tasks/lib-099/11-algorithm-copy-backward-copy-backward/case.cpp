#include <algorithm>
#include <cstdio>
int main() {
    int a[] = {1,2,3,4,5};
    int b[5] = {0,0,0,0,0};
    std::copy_backward(a, a + 5, b + 5);
    std::printf("b=%d%d%d%d%d\n", b[0], b[1], b[2], b[3], b[4]);
    return 0;
}
