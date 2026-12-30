// 13-ranges-uninitialized_value_construct — (C++20, P0896R4)
// Why: value-initialize in raw storage (zeroes trivial types), ranges form.
#include <memory>
#include <cstdio>
#include <cstring>

struct Z { int v; };          // trivial: value-init zeroes v
struct D {
    static inline int ctor = 0;
    int v;
    D() : v(7) { ++ctor; }
    ~D() = default;
};

int main() {
    alignas(Z) unsigned char zbuf[4 * sizeof(Z)];
    std::memset(zbuf, 0x5A, sizeof zbuf);   // dirty raw bytes, no live Z objects
    Z* z = reinterpret_cast<Z*>(zbuf);
    Z* r = std::ranges::uninitialized_value_construct(z, z + 4);
    std::printf("ret=%ld vals=%d,%d,%d,%d\n", (long)(r - z), z[0].v, z[1].v, z[2].v, z[3].v);
    // boundary: empty range
    Z* e = std::ranges::uninitialized_value_construct(z, z);
    std::printf("empty_ret=%d\n", (int)(e == z));
    // non-trivial class: default ctor runs
    alignas(D) unsigned char dbuf[2 * sizeof(D)];
    D* d = reinterpret_cast<D*>(dbuf);
    D* dr = std::ranges::uninitialized_value_construct(d, d + 2);
    std::printf("nontriv ret=%ld ctor=%d v=%d\n", (long)(dr - d), D::ctor, d[0].v);
    d[0].~D(); d[1].~D();
    // range overload (fresh bytes, dirty then value-constructed)
    alignas(Z) unsigned char zbuf2[2 * sizeof(Z)];
    std::memset(zbuf2, 0x5A, sizeof zbuf2);
    Z* z2 = reinterpret_cast<Z*>(zbuf2);
    auto rng = std::ranges::subrange(z2, z2 + 2);
    Z* rr = std::ranges::uninitialized_value_construct(rng);
    std::printf("rng_ret=%ld vals=%d,%d\n", (long)(rr - z2), z2[0].v, z2[1].v);
}
