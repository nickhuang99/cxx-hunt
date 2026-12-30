// minimal repro: C++17 [sf.cmath]/3 declares float expint(float num) -> float;
// ftlc has only double expint(double...) + expintf(...), so std::expint(1.0f) is double.
#include <cmath>
#include <cstdio>
#include <type_traits>
static_assert(std::is_same<decltype(std::expint(1.0f)), float>::value, "expint(float) must return float");
int main() { std::printf("%zu\n", sizeof(std::expint(1.0f))); return 0; }
