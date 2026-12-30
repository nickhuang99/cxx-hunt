// std::scoped_allocator_adaptor::operator== (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/scoped_allocator_adaptor/operator_cmp.html
#include <scoped_allocator>
#include <memory>
#include <cstdio>
int main(){ using A = std::scoped_allocator_adaptor<std::allocator<int>>;
  A a, b; printf("%d\n", (int)(a == b)); return 0; }
