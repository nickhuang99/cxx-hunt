#include <algorithm>
#include <cstdio>
int main() {
    int a[] = {5,3,4,1,2};
    int out[3] = {0,0,0};
    int* e = std::partial_sort_copy(a, a + 5, out, out + 3);
    std::printf("n=%d out=%d%d%d\n", (int)(e - out), out[0], out[1], out[2]);
    return 0;
}
