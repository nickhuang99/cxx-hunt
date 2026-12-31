#include <array>
#include <cstdio>
int main() {
    std::array<int, 3> a = {{1, 2, 3}};
    printf("%d %d %d\n", (int)a.size(), a[0], a[2]);
    return 0;
}
