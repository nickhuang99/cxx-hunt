#include <future>
#include <memory>
#include <cstdio>
int main() {
    bool t = std::uses_allocator<std::packaged_task<int()>, std::allocator<int> >::value;
    bool f = std::uses_allocator<std::packaged_task<int()>, int>::value;
    std::printf("t=%d f=%d\n", (int)t, (int)f);
    return 0;
}
