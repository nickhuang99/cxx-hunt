// 02-ranges-uninitialized_copy — std::ranges::uninitialized_copy (C++20, P0896R4)
// Why: range-based niebloid form of std::uninitialized_copy that returns
// uninitialized_copy_result<I,O> {in, out} so callers learn how far construction went
// (needed for exception cleanup and partial copies where output is shorter than input).
#include <memory>
#include <cstdio>
#include <string>
#include <vector>

struct T {
    static inline int ctor = 0;
    int v;
    T(int x) : v(x) { ++ctor; }
    T(const T& o) : v(o.v) { ++ctor; }
    T(T&& o) noexcept : v(o.v) { ++ctor; }
    ~T() = default;
};

int main() {
    // (1) four-iterator overload over non-trivial std::string
    std::vector<std::string> src = {"alpha", "beta", "gamma"};
    alignas(std::string) unsigned char buf[3 * sizeof(std::string)];
    std::string* out = reinterpret_cast<std::string*>(buf);
    auto r = std::ranges::uninitialized_copy(src.begin(), src.end(), out, out + 3);
    std::printf("in_end=%d out_end=%d n=%ld\n", (int)(r.in == src.end()),
                (int)(r.out == out + 3), (long)(r.out - out));
    for (int i = 0; i < 3; ++i) std::printf("s%d=%s\n", i, out[i].c_str());
    for (int i = 0; i < 3; ++i) std::destroy_at(out + i);
    // boundary: empty input range -> {ifirst, ofirst}, nothing constructed
    auto e = std::ranges::uninitialized_copy(src.begin(), src.begin(), out, out + 3);
    std::printf("empty_in=%d empty_out=%d\n", (int)(e.in == src.begin()), (int)(e.out == out));
    // boundary: output range shorter than input -> stops at olast
    std::vector<T> ts;
    ts.emplace_back(1); ts.emplace_back(2); ts.emplace_back(3); ts.emplace_back(4);
    alignas(T) unsigned char tbuf[2 * sizeof(T)];
    T* tout = reinterpret_cast<T*>(tbuf);
    auto r2 = std::ranges::uninitialized_copy(ts.begin(), ts.end(), tout, tout + 2);
    std::printf("partial in=%ld out=%ld ctor=%d vals=%d,%d\n",
                (long)(r2.in - ts.begin()), (long)(r2.out - tout), T::ctor,
                tout[0].v, tout[1].v);
    tout[0].~T(); tout[1].~T();
    // boundary: output longer than input (olast beyond needed) -> stops at ilast
    auto r3 = std::ranges::uninitialized_copy(ts.begin(), ts.begin() + 1, tout, tout + 2);
    std::printf("short_in=%ld out=%ld\n", (long)(r3.in - ts.begin()), (long)(r3.out - tout));
    tout[0].~T();
}
