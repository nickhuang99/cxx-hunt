// P2686R5: constexpr structured bindings and references to constexpr variables (ISO C++26)
#include <cstdio>
#include <utility>
struct S { int a; int b; };
constexpr S s{3, 4};
constexpr auto& [x, y] = s;
constexpr auto p = std::pair(1, 2);
constexpr auto [pa, pb] = p;
constexpr int c = 5;
constexpr const int& r = c;
static_assert(x == 3 && y == 4 && pa == 1 && pb == 2 && r == 5);
int main() { std::printf("%d %d %d %d %d\n", x, y, pa, pb, r); return 0; }
