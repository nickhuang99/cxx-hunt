// std::uses_allocator<std::packaged_task> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/packaged_task/uses_allocator.html
#include <future>
#include <memory>
#include <cstdio>
int main(){ printf("%d\n", (int)std::uses_allocator<std::packaged_task<int()>, std::allocator<int>>::value); return 0; }
