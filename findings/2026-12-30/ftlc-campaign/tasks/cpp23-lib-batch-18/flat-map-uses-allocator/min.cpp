#include <memory>
#include <flat_map>
#include <cstdio>
int main() {
  std::printf("void=%d alloc=%d\n",
    (int)std::uses_allocator<std::flat_map<int,int>, void>::value,
    (int)std::uses_allocator<std::flat_map<int,int>, std::allocator<int>>::value);
}
