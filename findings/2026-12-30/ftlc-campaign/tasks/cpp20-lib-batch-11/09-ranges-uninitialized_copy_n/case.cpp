// 09-ranges-uninitialized_copy_n — std::ranges::uninitialized_copy_n (C++20, P0896R4)
// Why: counted input form returning uninitialized_copy_n_result<I,O> {in, out}.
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
    std::vector<std::string> src = {"a", "bb", "ccc"};
    alignas(std::string) unsigned char buf[2 * sizeof(std::string)];
    std::string* out = reinterpret_cast<std::string*>(buf);
    auto r = std::ranges::uninitialized_copy_n(src.begin(), 2, out, out + 2);
    std::printf("in=%ld out=%ld s0=%s s1=%s\n", (long)(r.in - src.begin()),
                (long)(r.out - out), out[0].c_str(), out[1].c_str());
    for (int i = 0; i < 2; ++i) std::destroy_at(out + i);
    // boundary: count == 0
    auto r0 = std::ranges::uninitialized_copy_n(src.begin(), 0, out, out + 2);
    std::printf("zero in=%ld out=%ld\n", (long)(r0.in - src.begin()), (long)(r0.out - out));
    // boundary: output sentinel reached before count exhausted
    std::vector<T> ts;
    ts.emplace_back(1); ts.emplace_back(2); ts.emplace_back(3);
    alignas(T) unsigned char tbuf[1 * sizeof(T)];
    T* tout = reinterpret_cast<T*>(tbuf);
    auto r2 = std::ranges::uninitialized_copy_n(ts.begin(), 3, tout, tout + 1);
    std::printf("partial in=%ld out=%ld ctor=%d v=%d\n", (long)(r2.in - ts.begin()),
                (long)(r2.out - tout), T::ctor, tout[0].v);
    tout[0].~T();
}
