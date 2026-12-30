// 07-ranges-destroy_n — std::ranges::destroy_n (C++20, P0896R4)
// Why: destroy exactly n objects starting at first; returns the iterator past
// the last destroyed element.
#include <memory>
#include <cstdio>

struct D {
    static inline int alive = 0;
    int v;
    explicit D(int x) : v(x) { ++alive; }
    ~D() { --alive; }
};

int main() {
    alignas(D) unsigned char buf[5 * sizeof(D)];
    D* p = reinterpret_cast<D*>(buf);
    for (int i = 0; i < 5; ++i) std::construct_at(p + i, i);
    D* r = std::ranges::destroy_n(p, 2);
    std::printf("ret=%ld alive=%d\n", (long)(r - p), D::alive);
    // boundary: n == 0 -> returns first, destroys nothing
    D* r0 = std::ranges::destroy_n(p + 2, 0);
    std::printf("zero_ret=%ld alive=%d\n", (long)(r0 - p), D::alive);
    // destroy the remaining 3
    D* r2 = std::ranges::destroy_n(r, 3);
    std::printf("rest_ret=%ld alive=%d\n", (long)(r2 - p), D::alive);
    // noexcept per signature
    std::printf("noexcept=%d\n", (int)noexcept(std::ranges::destroy_n(p, 0)));
}
