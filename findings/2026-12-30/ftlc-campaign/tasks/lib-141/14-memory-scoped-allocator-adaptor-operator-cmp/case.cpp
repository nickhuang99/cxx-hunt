#include <scoped_allocator>
#include <cstdio>
int main() {
    std::scoped_allocator_adaptor<std::allocator<int>> a, b;
    std::printf("eq=%d ne=%d\n", (int)(a == b), (int)(a != b));
    return 0;
}
