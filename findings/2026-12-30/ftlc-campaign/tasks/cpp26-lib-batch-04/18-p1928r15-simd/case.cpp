// P1928R15 <simd> data-parallel types (C++26) — as implemented by libstdc++ (std::simd::vec)
#include <simd>
#include <cstdio>
int main() {
  std::simd::vec<int, 4> v([](auto i) { return (int)i; });
  auto c = v + 1;
  std::printf("%d %d\n", (int)c.size(), (int)c[3]);
}
