#include <memory>
#include <flat_set>
#include <cstdio>
int main(){ std::printf("%d\n", (int)std::uses_allocator<std::flat_multiset<int>, std::allocator<int>>::value); }
