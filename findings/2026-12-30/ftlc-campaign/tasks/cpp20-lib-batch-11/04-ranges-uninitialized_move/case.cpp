// 04-ranges-uninitialized_move — std::ranges::uninitialized_move (C++20, P0896R4)
// Why: range-based niebloid returning uninitialized_move_result<I,O> {in, out};
// moves objects into raw storage so callers learn the exact consumed extent.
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
    std::vector<std::string> src = {"one", "two", "three"};
    alignas(std::string) unsigned char buf[3 * sizeof(std::string)];
    std::string* out = reinterpret_cast<std::string*>(buf);
    auto r = std::ranges::uninitialized_move(src.begin(), src.end(), out, out + 3);
    std::printf("in_end=%d out_end=%d n=%ld\n", (int)(r.in == src.end()),
                (int)(r.out == out + 3), (long)(r.out - out));
    for (int i = 0; i < 3; ++i)
        std::printf("o%d=%s s%d=%s\n", i, out[i].c_str(), i, src[i].c_str());
    for (int i = 0; i < 3; ++i) std::destroy_at(out + i);
    // boundary: empty input range
    auto e = std::ranges::uninitialized_move(src.begin(), src.begin(), out, out + 3);
    std::printf("empty_in=%d empty_out=%d\n", (int)(e.in == src.begin()), (int)(e.out == out));
    // boundary: source longer than destination -> stops at olast, moved count = 2
    std::vector<M> ms;
    ms.emplace_back("a"); ms.emplace_back("b"); ms.emplace_back("c");
    alignas(M) unsigned char mbuf[2 * sizeof(M)];
    M* mo = reinterpret_cast<M*>(mbuf);
    auto r2 = std::ranges::uninitialized_move(ms.begin(), ms.end(), mo, mo + 2);
    std::printf("partial in=%ld moved=%d vals=%s,%s\n",
                (long)(r2.in - ms.begin()), M::moved, mo[0].s.c_str(), mo[1].s.c_str());
    mo[0].~M(); mo[1].~M();
    // range overload (3): both arguments passed as ranges (subrange)
    auto rng = std::ranges::subrange(src.begin(), src.begin() + 1);
    auto dst = std::ranges::subrange(out, out + 1);
    auto r3 = std::ranges::uninitialized_move(rng, dst);
    std::printf("range in=%ld out=%ld first=%s\n", (long)(r3.in - src.begin()),
                (long)(r3.out - out), out[0].c_str());
    std::destroy_at(out);
}
