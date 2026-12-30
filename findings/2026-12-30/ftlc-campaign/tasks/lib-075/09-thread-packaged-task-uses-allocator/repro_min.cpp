// std::uses_allocator<std::packaged_task<R>, Alloc> is true_type since C++11 (removed in C++17,
// P0591R4? no: cppreference "since C++11 (removed in C++17)"); gcc/clang report t=1, ftlc t=0.
#include <future>
#include <memory>
#include <cstdio>
int main() {
    std::printf("t=%d\n", (int)std::uses_allocator<std::packaged_task<int()>, std::allocator<int> >::value);
    return 0;
}
