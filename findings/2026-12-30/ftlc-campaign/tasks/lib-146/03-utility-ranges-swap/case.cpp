#include <utility>
#include <cstdio>
int main() {
    int x = 1, y = 2;
    std::ranges::swap(x, y);
    std::printf("%d %d\n", x, y);
    return 0;
}
