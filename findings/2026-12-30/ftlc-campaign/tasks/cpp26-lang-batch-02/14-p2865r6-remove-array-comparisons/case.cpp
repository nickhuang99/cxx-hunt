// P2865R6: removed deprecated array comparisons in C++26 (ISO C++26 [over.built])
#include <cstdio>
int a[2] = {1, 2}, b[2] = {1, 2};
int main() {
    int* p = a;
    std::printf("%d %d\n", (int)(a == p), (int)(+a == +b));
    return 0;
}
