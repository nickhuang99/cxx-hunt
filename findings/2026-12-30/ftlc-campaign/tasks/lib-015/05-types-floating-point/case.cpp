#include <stdfloat>
#include <cstdio>
int main(){
  std::float32_t a = 1.5f;
  std::float64_t b = 2.5;
  printf("%.1f %.1f %d\n", (double)a, (double)b, (int)sizeof(std::float32_t));
}
