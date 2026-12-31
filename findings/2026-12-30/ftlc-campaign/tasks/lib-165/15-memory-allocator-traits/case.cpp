#include <memory>
#include <cstdio>
int main() {
    std::allocator<int> a;
    typedef std::allocator_traits<std::allocator<int> > T;
    int* p = T::allocate(a, 1);
    T::construct(a, p, 42);
    std::printf("v=%d eq=%d\n", *p, (int)T::is_always_equal::value);
    T::destroy(a, p);
    T::deallocate(a, p, 1);
    return 0;
}
