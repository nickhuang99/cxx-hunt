// Probe: why clang 23.1.7 rejects std::sqrt in a constant expression while gcc16/ftlc accept
#include <cmath>
#include <cstdlib>
constexpr double a = std::sqrt(9.0);
constexpr double b = __builtin_sqrt(9.0);
constexpr int c = std::abs(-5);
int main(){ return (int)a + (int)b + c; }
