#include <queue>
#include <memory>
#include <cstdio>
int main() {
    printf("%d %d\n", (int)std::uses_allocator<std::queue<int>, std::allocator<int> >::value,
           (int)std::uses_allocator<std::queue<int>, int>::value);
    return 0;
}
