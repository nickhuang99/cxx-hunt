#include <array>
#include <utility>
#include <cstdio>
int main() {
    std::array<int, 2> a = {{1, 2}}, b = {{3, 4}};
    std::swap(a, b);
    printf("%d %d %d %d\n", a[0], a[1], b[0], b[1]);
    return 0;
}
