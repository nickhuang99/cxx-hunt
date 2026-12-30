// minimal repro: C++17 [sf.cmath]/3 declares float legendre(unsigned l, float x) -> float;
// ftlc has only double legendre(double...) + legendref(...), so std::legendre(3, 0.25f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::legendre(3, 0.25f)), float>::value, "legendre(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::legendre(3, 0.25f))); return 0; }
