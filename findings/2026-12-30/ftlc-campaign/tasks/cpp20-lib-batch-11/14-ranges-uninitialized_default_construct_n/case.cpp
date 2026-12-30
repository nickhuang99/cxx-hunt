// 14-ranges-uninitialized_default_construct_n — (C++20, P0896R4)
// Why: counted default-construct in raw storage; returns past-the-last iterator.
#include <memory>
#include <cstdio>

struct D {
    static inline int ctor = 0;
    int v;
    D() : v(42) { ++ctor; }
    ~D() = default;
};

int main() {
    alignas(D) unsigned char buf[3 * sizeof(D)];
    D* p = reinterpret_cast<D*>(buf);
    D* r = std::ranges::uninitialized_default_construct_n(p, 3);
    std::printf("ret=%ld ctor=%d v=%d\n", (long)(r - p), D::ctor, p[0].v);
    for (int i = 0; i < 3; ++i) std::destroy_at(p + i);
    // boundary: count == 0
    D* r0 = std::ranges::uninitialized_default_construct_n(p, 0);
    std::printf("zero_ret=%d ctor=%d\n", (int)(r0 == p), D::ctor);
    // boundary: default-init of a trivially default-constructible type
    // (v stays indeterminate: check only the returned iterator)
    struct Z { int v; };
    alignas(Z) unsigned char zbuf[2 * sizeof(Z)];
    Z* z = reinterpret_cast<Z*>(zbuf);
    Z* zr = std::ranges::uninitialized_default_construct_n(z, 2);
    std::printf("triv_ret=%ld\n", (long)(zr - z));
}
