#include <stdfloat>
#include <cstdio>
int main(){ std::float32_t x = 1.0f32/3.0f32;
  std::printf("%d %d\n", (int)sizeof(x), (int)(x > 0.3f32)); }
