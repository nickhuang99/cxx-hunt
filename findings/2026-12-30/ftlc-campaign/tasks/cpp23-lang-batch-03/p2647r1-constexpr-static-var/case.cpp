// P2647R1 permitting static constexpr variables in constexpr functions
#include <cstdio>
constexpr int f(int x) { static constexpr int base = 100; return base + x; }
static_assert(f(1) == 101);
constexpr int g(int x) { static constexpr int t[] = {1,2,3}; return t[x]; }
static_assert(g(2) == 3);
int main(){ std::printf("%d %d\n", f(5), g(1)); }
