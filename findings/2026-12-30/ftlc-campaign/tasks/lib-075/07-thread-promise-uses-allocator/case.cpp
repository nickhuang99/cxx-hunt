#include <future>
#include <memory>
#include <cstdio>
int main() {
    bool t = std::uses_allocator<std::promise<int>, std::allocator<int> >::value;
    bool f = std::uses_allocator<std::promise<int>, int>::value;
    std::promise<int> p(std::allocator_arg, std::allocator<int>());
    p.set_value(1);
    std::printf("t=%d f=%d\n", (int)t, (int)f);
    return 0;
}
