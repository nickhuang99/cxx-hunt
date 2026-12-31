#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4};
    int* p = &v[1];
    std::printf("contig=%d diff=%d\n", (int)(p + 1 == &v[2]), (int)(&v[3] - &v[0]));
    return 0;
}
