#include <valarray>
#include <cstdio>
int main() {
    std::valarray<int> a{1, 2, 3};
    a = a * 2;
    std::printf("sum=%d\n", (int)a.sum());
    return 0;
}
