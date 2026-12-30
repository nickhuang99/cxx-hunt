// cpp23-lib-batch-17 / uses_allocator<std::tuple> (P2165R4-era [tuple.helper] utility/tuple/uses allocator)
#include <tuple>
#include <type_traits>
#include <memory>
#include <cstdio>
int main() {
  using T = std::tuple<int, std::string>;
  static_assert(std::uses_allocator<T, std::allocator<int>>::value);
  static_assert(std::uses_allocator<T, std::allocator<void>>::value);  // unconditional specialization for any Alloc
  static_assert(std::uses_allocator<std::tuple<>, int>::value);
  static_assert(std::uses_allocator_v<T, std::allocator<char>>);
  static_assert(!std::uses_allocator<int, std::allocator<int>>::value);
  static_assert(!std::uses_allocator<std::pair<int,int>, std::allocator<int>>::value);
  std::printf("tuple=%d int=%d pair=%d\n",
    (int)std::uses_allocator<T, std::allocator<int>>::value,
    (int)std::uses_allocator<int, std::allocator<int>>::value,
    (int)std::uses_allocator<std::pair<int,int>, std::allocator<int>>::value);
}
