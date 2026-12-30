// P3508R0/P3369R0 constexpr for specialized memory algorithms (C++26)
#include <memory>
#include <cstdio>
constexpr int f() {
  int src[3] = {1, 2, 3};
  int dst[3] = {0, 0, 0};
  std::uninitialized_copy(src, src + 3, dst);
  int s = dst[0] + dst[1] + dst[2];
  std::destroy(dst, dst + 3);
  return s;
}
static_assert(f() == 6);
int main() { std::printf("%d\n", f()); }
