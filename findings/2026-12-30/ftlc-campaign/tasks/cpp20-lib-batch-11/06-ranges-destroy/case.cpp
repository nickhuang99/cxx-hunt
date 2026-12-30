// 06-ranges-destroy — std::ranges::destroy (C++20, P0896R4)
// Why: niebloid destroy over a range/sentinel, returning the end iterator,
// for RAII-free containers that manage raw storage themselves.
#include <memory>
#include <cstdio>
#include <vector>

struct D {
    static inline int alive = 0;
    int v;
    explicit D(int x) : v(x) { ++alive; }
    ~D() { --alive; }
};

int main() {
    alignas(D) unsigned char buf[4 * sizeof(D)];
    D* p = reinterpret_cast<D*>(buf);
    for (int i = 0; i < 4; ++i) std::construct_at(p + i, i + 1);
    std::printf("alive0=%d\n", D::alive);
    D* r = std::ranges::destroy(p, p + 3);
    std::printf("ret_end=%d alive1=%d\n", (int)(r == p + 3), D::alive);
    // range overload
    D* d = std::ranges::destroy(std::ranges::subrange(p + 3, p + 4));
    std::printf("rng_ret=%d alive2=%d\n", (int)(d == p + 4), D::alive);
    // boundary: empty range does nothing, returns first
    D* e = std::ranges::destroy(p, p);
    std::printf("empty_ret=%d alive3=%d\n", (int)(e == p), D::alive);
    // vector as iterable range
    std::vector<D> v; v.emplace_back(10); v.emplace_back(11);
    std::printf("vec_alive=%d\n", D::alive);
    // (destroy on a live vector would double-destroy: not done — use destructor path)
}
