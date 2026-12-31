#include <stack>
#include <memory>
#include <cstdio>
int main() {
    printf("%d\n", (int)std::uses_allocator<std::stack<int>, std::allocator<int> >::value);
    return 0;
}
