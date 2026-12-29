// P2156R1: standard attributes may appear more than once in an attribute-list (DR against C++11)
#include <cstdio>

[[nodiscard]] [[nodiscard]] int f() { return 7; }
[[nodiscard, nodiscard]] int k() { return 9; }
[[deprecated("a")]] [[deprecated("b")]] int g() { return 8; }
int h([[maybe_unused]] [[maybe_unused]] int x) { return x; }
int main() {
    int a = f(), b = g(), c = h(5), d = k();
    std::printf("%d %d %d %d\n", a, b, c, d);
    return 0;
}
