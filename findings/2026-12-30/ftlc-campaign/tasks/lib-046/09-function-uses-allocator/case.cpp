// std::uses_allocator<std::function> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/function/uses_allocator.html
#include <functional>
#include <memory>
#include <cstdio>
int main(){ printf("%d\n", (int)std::uses_allocator<std::function<void()>, std::allocator<int>>::value); return 0; }
