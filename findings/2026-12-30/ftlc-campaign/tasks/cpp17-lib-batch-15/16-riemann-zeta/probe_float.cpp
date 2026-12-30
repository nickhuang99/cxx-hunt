// minimal repro: C++17 [sf.cmath]/3 declares float riemann_zeta(float s) -> float;
// ftlc has only double riemann_zeta(double...) + riemann_zetaf(...), so std::riemann_zeta(2.0f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::riemann_zeta(2.0f)), float>::value, "riemann_zeta(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::riemann_zeta(2.0f))); return 0; }
