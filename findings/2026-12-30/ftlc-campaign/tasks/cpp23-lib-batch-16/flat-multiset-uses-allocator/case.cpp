#include <memory>
#include <flat_set>
#include <cstdio>
int main(){
  std::printf("alloc=%d void=%d\n",
    (int)std::uses_allocator<std::flat_multiset<int>, std::allocator<int>>::value,
    (int)std::uses_allocator<std::flat_multiset<int>, void>::value);
}
