// P0154R1 Hardware interference size
#include <new>
#include <cstdio>
#include <cstddef>
int main(){
  constexpr std::size_t d = std::hardware_destructive_interference_size;
  constexpr std::size_t c = std::hardware_constructive_interference_size;
  static_assert(d >= c, "destructive >= constructive");
  static_assert(c >= 16, "sane minimum");
  static_assert((d & (d-1)) == 0, "power of two");
  // two objects in one cache line share destructive size
  struct alignas(c) Pair { int a; int b; };
  std::printf("d=%zu c=%zu pair=%zu maxalign=%zu\n", d, c, sizeof(Pair), alignof(std::max_align_t));
  return 0;
}
