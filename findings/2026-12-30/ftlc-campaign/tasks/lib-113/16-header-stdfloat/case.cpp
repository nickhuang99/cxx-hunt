#include <stdfloat>
#include <cstdio>
int main(){ std::float64_t d = 1.5f64; std::float32_t f = 2.5f32; std::float16_t h = 1.0f16;
  std::printf("%d %d %d\n", (int)sizeof(d), (int)sizeof(f), (int)sizeof(h)); }
