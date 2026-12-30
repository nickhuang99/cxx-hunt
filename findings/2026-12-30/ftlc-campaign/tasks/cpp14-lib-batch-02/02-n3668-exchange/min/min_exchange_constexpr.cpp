#include <utility>
#include <cstdio>
// constexpr std::exchange in C++14
constexpr int g(int x) { return std::exchange(x, x + 1); }
int main() {
    static_assert(g(4) == 4, "exchange usable in constant expression");
    int a = 1;
    int r = std::exchange(a, a + 1);
    std::printf("r=%d a=%d cv=%d\n", r, a, g(4));
    return 0;
}
