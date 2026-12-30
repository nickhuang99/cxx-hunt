// P1020R1 (+P1973R1) — Smart pointer creation with default initialization
// (make_unique_for_overwrite / make_shared_for_overwrite / allocate_shared_for_overwrite)
#include <memory>
#include <cstdio>
#include <cstddef>

struct Counting {
    static int default_ctors;
    int v;
    Counting() : v(42) { ++default_ctors; }   // user-provided default ctor
    explicit Counting(int x) : v(x) { ++default_ctors; }
};
int Counting::default_ctors = 0;

int main() {
    // make_unique_for_overwrite<T>() -> default-initialization, user-provided default ctor runs
    auto p1 = std::make_unique_for_overwrite<Counting>();
    // array form: N objects default-initialized
    auto p2 = std::make_unique_for_overwrite<Counting[]>(3);
    // make_shared_for_overwrite<T>()
    auto p3 = std::make_shared_for_overwrite<Counting>();
    // allocate_shared_for_overwrite with an allocator
    std::allocator<Counting> al;
    auto p4 = std::allocate_shared_for_overwrite<Counting>(al);
    int ctor_n = Counting::default_ctors;
    // int default-init: value undefined, but the object exists and is writable
    auto pi = std::make_unique_for_overwrite<int>();
    *pi = 99;
    long* ai = new long[2];
    (void)ai; delete[] ai;
    // array with zero-length (allowed)
    auto pz = std::make_unique_for_overwrite<int[]>(0);
    std::printf("v=%d,%d,%d,%d,%d ctor_n=%d pi=%d pz_null=%d\n",
                p1->v, p2[0].v, p2[2].v, p3->v, p4->v, ctor_n, *pi, pz == nullptr ? 1 : 0);
    return 0;
}
