#include <valarray>
#include <cstdio>
int main() {
    std::valarray<int> a{1, 2}, b{3, 4};
    swap(a, b);
    std::printf("a0=%d b0=%d\n", a[0], b[0]);
    return 0;
}
