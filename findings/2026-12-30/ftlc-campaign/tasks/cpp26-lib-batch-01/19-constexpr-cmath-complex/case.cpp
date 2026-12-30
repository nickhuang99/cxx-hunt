#include <cmath>
#include <cstdio>
int main(){
  constexpr double a = std::sqrt(16.0);
  constexpr double b = std::pow(2.0, 10.0);
  constexpr double c = std::abs(-3.5);
  constexpr double d = std::sin(0.0);
  std::printf("a=%.0f b=%.0f c=%.1f d=%.0f\n", a, b, c, d);
}
