// cpp23-lib-batch-18 / std::uses_allocator<std::stack>  [C++11 <stack> adaptor trait]
#include <memory>
#include <stack>
#include <vector>
#include <deque>
#include <type_traits>
static_assert(
  std::uses_allocator<std::stack<int>, void>::value == false &&
  std::uses_allocator<std::stack<int>, std::allocator<int>>::value == true);
static_assert(std::uses_allocator<std::stack<int, std::vector<int>>, std::allocator<int>>::value == true);
static_assert(!std::uses_allocator_v<std::stack<int>, int>);
static_assert(std::is_same_v<std::stack<int>::value_type, int>);
#include <cstdio>
int main() {
  std::stack<int> s;
  s.push(1);
  std::printf("ua_void=%d ua_alloc=%d ua_int=%d sz=%zu\n",
    (int)std::uses_allocator<std::stack<int>, void>::value,
    (int)std::uses_allocator<std::stack<int>, std::allocator<int>>::value,
    (int)std::uses_allocator<std::stack<int>, int>::value, s.size());
}
