#include <queue>
#include <memory>
#include <cstdio>
int main() {
    printf("%d\n", (int)std::uses_allocator<std::queue<int>, std::allocator<int> >::value);
    return 0;
}
