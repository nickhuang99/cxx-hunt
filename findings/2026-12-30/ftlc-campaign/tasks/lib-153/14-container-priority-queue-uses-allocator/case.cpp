#include <queue>
#include <memory>
#include <cstdio>
int main() {
    printf("%d %d\n", (int)std::uses_allocator<std::priority_queue<int>, std::allocator<int> >::value,
           (int)std::uses_allocator<std::priority_queue<int>, int>::value);
    return 0;
}
