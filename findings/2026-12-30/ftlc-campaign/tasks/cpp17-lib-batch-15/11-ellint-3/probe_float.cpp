// minimal repro: C++17 [sf.cmath]/3 declares float ellint_3(float k, float nu, float phi) -> float;
// ftlc has only double ellint_3(double...) + ellint_3f(...), so std::ellint_3(0.5f, 0.5f, 1.0f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::ellint_3(0.5f, 0.5f, 1.0f)), float>::value, "ellint_3(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::ellint_3(0.5f, 0.5f, 1.0f))); return 0; }
