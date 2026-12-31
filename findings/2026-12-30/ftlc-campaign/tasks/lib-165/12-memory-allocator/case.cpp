#include <memory>
#include <cstdio>
int main() {
    std::allocator<int> a;
    int* p = a.allocate(2);
    a.construct(&p[0], 7);
    std::printf("v=%d same=%d\n", p[0], (int)(std::allocator<int>::rebind<double>::other().max_size() > 0));
    a.destroy(&p[0]);
    a.deallocate(p, 2);
    return 0;
}
