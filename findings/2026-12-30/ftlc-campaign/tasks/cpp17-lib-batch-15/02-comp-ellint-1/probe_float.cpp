// minimal repro: C++17 [sf.cmath]/3 declares float comp_ellint_1(float k) -> float;
// ftlc has only double comp_ellint_1(double...) + comp_ellint_1f(...), so std::comp_ellint_1(0.5f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::comp_ellint_1(0.5f)), float>::value, "comp_ellint_1(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::comp_ellint_1(0.5f))); return 0; }
