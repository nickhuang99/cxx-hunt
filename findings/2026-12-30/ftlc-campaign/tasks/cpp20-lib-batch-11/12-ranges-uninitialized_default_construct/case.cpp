// 12-ranges-uninitialized_default_construct — (C++20, P0896R4)
// Why: default-construct in raw storage (no value-init), ranges form returning past-the-end.
#include <memory>
#include <cstdio>

struct D {
    static inline int ctor = 0;
    int v;
    D() : v(42) { ++ctor; }  // not trivial, writes 42
    ~D() = default;
};

struct Z {  // trivially default-constructible: leaves v indeterminate
    int v;
};

int main() {
    alignas(D) unsigned char buf[3 * sizeof(D)];
    D* p = reinterpret_cast<D*>(buf);
    D* r = std::ranges::uninitialized_default_construct(p, p + 3);
    std::printf("ret=%ld ctor=%d v=%d\n", (long)(r - p), D::ctor, p[0].v);
    for (int i = 0; i < 3; ++i) std::destroy_at(p + i);
    // boundary: empty range
    D* e = std::ranges::uninitialized_default_construct(p, p);
    std::printf("empty_ret=%d ctor=%d\n", (int)(e == p), D::ctor);
    // trivial type: objects are constructed (indeterminate value — do not read v),
    // check only the returned iterator and that it compiles for a trivial type
    alignas(Z) unsigned char zbuf[2 * sizeof(Z)];
    Z* z = reinterpret_cast<Z*>(zbuf);
    Z* zr = std::ranges::uninitialized_default_construct(z, z + 2);
    std::printf("triv_ret=%ld\n", (long)(zr - z));
    // range overload
    auto rng = std::ranges::subrange(p, p + 2);
    D* rr = std::ranges::uninitialized_default_construct(rng);
    std::printf("rng_ret=%ld ctor=%d\n", (long)(rr - p), D::ctor);
    p[0].~D(); p[1].~D();
}
