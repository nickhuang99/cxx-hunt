// 11-ranges-uninitialized_move_n — std::ranges::uninitialized_move_n (C++20, P0896R4)
// Why: counted move into raw storage returning uninitialized_move_n_result<I,O>.
#include <memory>
#include <cstdio>
#include <string>
#include <vector>

struct M {
    static inline int moved = 0;
    std::string s;
    explicit M(std::string x) : s(std::move(x)) {}
    M(M&& o) noexcept : s(std::move(o.s)) { ++moved; }
    M(const M& o) : s(o.s) {}
    ~M() = default;
};

int main() {
    std::vector<std::string> src = {"p", "q", "r"};
    alignas(std::string) unsigned char buf[3 * sizeof(std::string)];
    std::string* out = reinterpret_cast<std::string*>(buf);
    auto r = std::ranges::uninitialized_move_n(src.begin(), 2, out, out + 3);
    std::printf("in=%ld out=%ld o0=%s o1=%s s0=%s s2=%s\n", (long)(r.in - src.begin()),
                (long)(r.out - out), out[0].c_str(), out[1].c_str(), src[0].c_str(), src[2].c_str());
    for (int i = 0; i < 2; ++i) std::destroy_at(out + i);
    // boundary: count == 0 -> nothing constructed
    auto r0 = std::ranges::uninitialized_move_n(src.begin(), 0, out, out + 3);
    std::printf("zero in=%ld out=%ld\n", (long)(r0.in - src.begin()), (long)(r0.out - out));
    // boundary: olast shorter than count
    std::vector<M> ms;
    ms.emplace_back("x"); ms.emplace_back("y"); ms.emplace_back("z");
    alignas(M) unsigned char mbuf[1 * sizeof(M)];
    M* mo = reinterpret_cast<M*>(mbuf);
    auto r2 = std::ranges::uninitialized_move_n(ms.begin(), 3, mo, mo + 1);
    std::printf("partial in=%ld moved=%d s=%s\n", (long)(r2.in - ms.begin()), M::moved, mo[0].s.c_str());
    mo[0].~M();
}
