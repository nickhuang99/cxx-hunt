// 15-ranges-uninitialized_value_construct_n — (C++20, P0896R4)
#include <memory>
#include <cstdio>
#include <cstring>

struct Z { int v; };
struct D {
    static inline int ctor = 0;
    int v;
    D() : v(7) { ++ctor; }
    ~D() = default;
};

int main() {
    alignas(Z) unsigned char zbuf[3 * sizeof(Z)];
    std::memset(zbuf, 0x5A, sizeof zbuf);
    Z* z = reinterpret_cast<Z*>(zbuf);
    Z* r = std::ranges::uninitialized_value_construct_n(z, 3);
    std::printf("ret=%ld vals=%d,%d,%d\n", (long)(r - z), z[0].v, z[1].v, z[2].v);
    // boundary: count == 0
    Z* r0 = std::ranges::uninitialized_value_construct_n(z, 0);
    std::printf("zero_ret=%d\n", (int)(r0 == z));
    alignas(D) unsigned char dbuf[2 * sizeof(D)];
    D* d = reinterpret_cast<D*>(dbuf);
    D* dr = std::ranges::uninitialized_value_construct_n(d, 2);
    std::printf("nontriv ret=%ld ctor=%d v=%d\n", (long)(dr - d), D::ctor, d[0].v);
    d[0].~D(); d[1].~D();
}
