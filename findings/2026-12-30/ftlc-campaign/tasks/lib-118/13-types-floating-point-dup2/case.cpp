#include <stdfloat>
#include <cstdio>
int main(){ std::float16_t h = 2.0f16;
  std::float64_t d = static_cast<std::float64_t>(h);
  std::printf("%d %d\n", (int)sizeof(h), (int)(d == 2.0)); }
