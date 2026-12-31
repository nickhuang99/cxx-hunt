#include <cstdio>
struct alignas(16) A { int x; };
static_assert(alignof(A) >= 16, "over-aligned");
int main() {
    alignas(8) char buf[16];
    thread_local int t = 2;
    int y = 3;
    decltype(y) z = y + 1;
    auto lam = [](int a) noexcept { return a * 2; };
    std::printf("a=%d t=%d z=%d l=%d sz=%zu\n", (int)alignof(A), t, z, lam(4), sizeof buf);
    return 0;
}
