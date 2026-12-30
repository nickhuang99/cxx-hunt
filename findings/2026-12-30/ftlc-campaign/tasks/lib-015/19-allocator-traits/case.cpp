#include <memory>
#include <type_traits>
#include <cstdio>
int main(){
  using T = std::allocator_traits<std::allocator<int>>;
  static_assert(std::is_same_v<T::value_type, int>);
  static_assert(std::is_same_v<T::pointer, int*>);
  static_assert(std::is_same_v<T::size_type, std::size_t>);
  std::allocator<int> a;
  int* p = T::allocate(a, 3);
  printf("%d %d %d\n", (int)(p != nullptr), (int)(T::max_size(a) >= 3), (int)T::is_always_equal::value);
  T::deallocate(a, p, 3);
}
