// minimal repro: C++17 [sf.cmath]/3 declares float laguerre(unsigned n, float x) -> float;
// ftlc has only double laguerre(double...) + laguerref(...), so std::laguerre(2, 0.5f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::laguerre(2, 0.5f)), float>::value, "laguerre(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::laguerre(2, 0.5f))); return 0; }
