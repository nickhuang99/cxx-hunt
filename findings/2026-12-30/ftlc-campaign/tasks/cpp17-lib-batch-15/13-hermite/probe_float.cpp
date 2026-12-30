// minimal repro: C++17 [sf.cmath]/3 declares float hermite(unsigned n, float x) -> float;
// ftlc has only double hermite(double...) + hermitef(...), so std::hermite(3, 0.5f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::hermite(3, 0.5f)), float>::value, "hermite(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::hermite(3, 0.5f))); return 0; }
