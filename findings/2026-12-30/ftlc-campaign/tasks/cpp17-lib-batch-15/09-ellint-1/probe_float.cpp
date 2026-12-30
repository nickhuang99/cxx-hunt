// minimal repro: C++17 [sf.cmath]/3 declares float ellint_1(float k, float phi) -> float;
// ftlc has only double ellint_1(double...) + ellint_1f(...), so std::ellint_1(0.5f, 1.0f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::ellint_1(0.5f, 1.0f)), float>::value, "ellint_1(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::ellint_1(0.5f, 1.0f))); return 0; }
