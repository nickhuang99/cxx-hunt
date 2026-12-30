#include <numbers>
#include <cmath>
#include <cstdio>
int main(){
  double pi = std::numbers::pi;
  std::printf("%d %d %.6f %.6f\n",
              (int)(std::fabs(std::numbers::e - 2.718281828459045) < 1e-12),
              (int)(std::numbers::pi_v<float> == (float)std::numbers::pi),
              std::numbers::sqrt2, std::numbers::ln2);
  static_assert(std::numbers::log2e > 0);
  std::printf("%.6f %.6f %.6f\n", std::numbers::phi, std::numbers::log10e, pi);
}
