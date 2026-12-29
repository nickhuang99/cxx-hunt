// P1467R9 Requirements for optional extended floating-point types (<stdfloat>)
#include <stdfloat>
#include <cstdio>
int main() {
#if defined(__STDCPP_FLOAT32_T__)
  std::float32_t f32 = 1.5f32;
  std::float64_t f64 = 2.5f64;
  std::printf("%d %d\n", (int)sizeof(f32), (int)sizeof(f64));
#else
  std::printf("no extended float types\n");
#endif
}
