// minimal repro: C++17 [sf.cmath]/3 declares float sph_legendre(unsigned l, unsigned m, float theta) -> float;
// ftlc has only double sph_legendre(double...) + sph_legendref(...), so std::sph_legendre(3, 0, 1.0f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::sph_legendre(3, 0, 1.0f)), float>::value, "sph_legendre(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::sph_legendre(3, 0, 1.0f))); return 0; }
