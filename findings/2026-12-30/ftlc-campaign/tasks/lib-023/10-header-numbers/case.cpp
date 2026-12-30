#include <numbers>
#include <cstdio>
#include <cmath>
#include <type_traits>
int main(){
  std::printf("pi=%.10Lf\n", (long double)std::numbers::pi);
  std::printf("pif=%.7f pid=%.15f\n", (double)std::numbers::pi_v<float>, (double)std::numbers::pi_v<double>);
  std::printf("e=%.10f phi=%.10f\n", (double)std::numbers::e, (double)std::numbers::phi);
  std::printf("ln2=%.10f ln10=%.10f\n", (double)std::numbers::ln2, (double)std::numbers::ln10);
  std::printf("sqrt2=%.10f sqrt3=%.10f\n", (double)std::numbers::sqrt2, (double)std::numbers::sqrt3);
  std::printf("invpi=%.10f invsqrtpi=%.10f\n", (double)std::numbers::inv_pi, (double)std::numbers::inv_sqrtpi);
  std::printf("egamma=%.10f\n", (double)std::numbers::egamma);
  static_assert(std::numbers::pi > 3.14 && std::numbers::pi < 3.15);
  std::printf("sz=%zu\n", sizeof(std::numbers::pi));
  std::printf("types=%d\n", (int)std::is_same_v<decltype(std::numbers::pi), double> ? 1 : 0);
}
