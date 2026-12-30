// C++17 deduction guide: scoped_allocator_adaptor(OuterAlloc, InnerAllocs...) -> scoped_allocator_adaptor<OuterAlloc, InnerAllocs...>
// libstdc++ 16.2.0 ships no guide for this class (host header gap) -> gcc/clang reject; ftlc accepts (correct per P0433R2).
#include <scoped_allocator>
#include <memory>
#include <type_traits>
int main() {
  std::allocator<int> o, i;
  std::scoped_allocator_adaptor ded(o, i);
  static_assert(std::is_same<decltype(ded),
      std::scoped_allocator_adaptor<std::allocator<int>, std::allocator<int>>>::value, "guide");
  (void)ded;
  return 0;
}
