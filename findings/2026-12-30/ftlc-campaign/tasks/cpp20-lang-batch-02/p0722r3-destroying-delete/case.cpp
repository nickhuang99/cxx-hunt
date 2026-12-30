// P0722R3 Destroying operator delete (C++20)
// [why] Allows a class to define `void operator delete(T*, std::destroying_delete_t)`
// so the deallocation function can run the destructor itself (needed for
// variable-size objects). FTM __cpp_impl_destroying_delete = 201806L.
#include <cstddef>
#include <cstdio>
#include <new>

struct D {
    int v;
    static int destroyed;
    static bool hook_called;
    ~D() { ++destroyed; }
    void operator delete(D* p, std::destroying_delete_t) {
        hook_called = true;
        p->~D();
        ::operator delete(p);
    }
};
int D::destroyed = 0;
bool D::hook_called = false;

int main() {
    D* p = new D{42};
    std::printf("%d ", p->v);
    delete p;
    std::printf("%d %d ", D::destroyed, (int)D::hook_called);
    // std::destroying_delete_t type is available via <new>
#ifdef __cpp_impl_destroying_delete
    std::printf("%ld\n", (long)__cpp_impl_destroying_delete);
#else
    std::printf("noFTM\n");
#endif
    return 0;
}
