#include <type_traits>
#include <cstdio>
struct L { int v; constexpr L(int x) : v(x) {} };
constexpr L g(5);
static_assert(g.v == 5, "constexpr");
int main() {
    std::printf("v=%d literal=%d\n", g.v, (int)std::is_literal_type<L>::value);
    return 0;
}
