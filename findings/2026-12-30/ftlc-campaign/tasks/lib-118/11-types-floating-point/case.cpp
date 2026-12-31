#include <stdfloat>
#include <cstdio>
#include <cmath>
int main(){ std::float64_t x = 1.5f64, y = 2.25f64;
  std::printf("%d %d\n", (int)sizeof(x), (int)(x + y == 3.75f64)); }
