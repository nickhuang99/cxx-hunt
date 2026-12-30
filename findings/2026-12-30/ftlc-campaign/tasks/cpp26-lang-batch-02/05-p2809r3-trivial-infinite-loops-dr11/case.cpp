// P2809R3 / DR11: trivial infinite loops are not undefined behavior (ISO C++26 [intro.progress])
#include <cstdio>
constexpr int f() { int i = 0; while (true) { if (++i == 7) return i; } }
static_assert(f() == 7);
int spin(int x) { while (true) { if (++x > 3) return x; } }
int for_inf(int x) { for (;;) { if (++x == 2) return x; } }
int do_inf(int x) { do { if (++x == 3) return x; } while (true); }
int main() { std::printf("%d %d %d %d\n", f(), spin(0), for_inf(0), do_inf(0)); return 0; }
