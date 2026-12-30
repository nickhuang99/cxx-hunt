// minimal repro: C++17 [sf.cmath]/3 declares float beta(float x, float y) -> float;
// ftlc has only double beta(double...) + betaf(...), so std::beta(2.0f, 3.0f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::beta(2.0f, 3.0f)), float>::value, "beta(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::beta(2.0f, 3.0f))); return 0; }
