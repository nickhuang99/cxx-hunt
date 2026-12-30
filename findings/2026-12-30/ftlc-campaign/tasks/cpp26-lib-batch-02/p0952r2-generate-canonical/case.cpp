#include <random>
#include <cstdio>
int main(){
  std::mt19937 e(42);
  double s = 0, mn = 1, mx = 0;
  for (int i = 0; i < 1000; ++i) {
    double v = std::generate_canonical<double, 53>(e);
    s += v; if (v < mn) mn = v; if (v > mx) mx = v;
  }
  printf("%.6f inrange=%d\n", s / 1000, (int)(mn >= 0.0 && mx < 1.0));
  std::mt19937 e2(7);
  long double v2 = std::generate_canonical<long double, 64>(e2);
  printf("%.10Lg\n", v2);
}
