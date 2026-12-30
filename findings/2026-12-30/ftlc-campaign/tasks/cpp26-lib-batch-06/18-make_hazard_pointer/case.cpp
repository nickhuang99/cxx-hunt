// [saferecl.hp.holder.nonmem] / P2530R3 (C++26, <hazard_pointer>):
//   hazard_pointer make_hazard_pointer();  void swap(hazard_pointer&, hazard_pointer&) noexcept;
#include <hazard_pointer>
#include <cstdio>
int main() {
  std::hazard_pointer a = std::make_hazard_pointer();
  std::hazard_pointer b = std::make_hazard_pointer();
  swap(a, b);
  std::printf("empty_a=%d empty_b=%d\n", (int)a.empty(), (int)b.empty());
}
