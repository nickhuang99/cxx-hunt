// minimal repro: C++17 [sf.cmath]/3 declares float ellint_2(float k, float phi) -> float;
// ftlc has only double ellint_2(double...) + ellint_2f(...), so std::ellint_2(0.5f, 1.0f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::ellint_2(0.5f, 1.0f)), float>::value, "ellint_2(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::ellint_2(0.5f, 1.0f))); return 0; }
