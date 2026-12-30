// cpp23-lib-batch-18 / std::uses_allocator<std::flat_map>  [P0429R9]
#include <memory>
#include <flat_map>
#include <type_traits>
static_assert(
  std::uses_allocator<std::flat_map<int, int>, void>::value == false &&
  std::uses_allocator<std::flat_map<int, int>, std::allocator<int>>::value == true);
static_assert(std::uses_allocator<std::flat_map<int, int>, std::allocator<char>>::value == true);
static_assert(!std::uses_allocator_v<std::flat_map<int, int>, int>);
#include <cstdio>
int main() {
  std::flat_map<int,int> m{{1,10}};
  std::printf("ua_void=%d ua_alloc=%d ua_int=%d sz=%zu\n",
    (int)std::uses_allocator<std::flat_map<int,int>, void>::value,
    (int)std::uses_allocator<std::flat_map<int,int>, std::allocator<int>>::value,
    (int)std::uses_allocator<std::flat_map<int,int>, int>::value, m.size());
}
