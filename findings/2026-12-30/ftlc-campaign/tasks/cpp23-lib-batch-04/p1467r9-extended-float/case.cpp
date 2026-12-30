#include <stdfloat>
#include <cstdio>
// P1467R9: extended floating-point types (std::float32_t, std::float64_t, ...)
int main(){ std::float32_t x = 1.5f; std::float64_t y = 2.5; std::printf("%d %d %.1f %.1f\n", (int)(x>0), (int)(y>0), (double)x, (double)y); }
