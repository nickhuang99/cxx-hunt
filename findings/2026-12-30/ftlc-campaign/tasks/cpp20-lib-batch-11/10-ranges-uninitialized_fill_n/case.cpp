// 10-ranges-uninitialized_fill_n — std::ranges::uninitialized_fill_n (C++20, P0896R4)
// Why: counted fill into raw storage; returns the iterator past the last
// constructed element.
#include <memory>
#include <cstdio>
#include <string>

struct T {
    int v;
    explicit T(int x) : v(x) {}
    T(const T& o) : v(o.v) {}
    ~T() = default;
};

int main() {
    alignas(std::string) unsigned char buf[3 * sizeof(std::string)];
    std::string* out = reinterpret_cast<std::string*>(buf);
    std::string* r = std::ranges::uninitialized_fill_n(out, 3, std::string("z"));
    std::printf("ret=%ld s=%s%s%s\n", (long)(r - out), out[0].c_str(), out[1].c_str(), out[2].c_str());
    for (int i = 0; i < 3; ++i) std::destroy_at(out + i);
    // boundary: count == 0
    std::string* r0 = std::ranges::uninitialized_fill_n(out, 0, std::string("q"));
    std::printf("zero_ret=%d\n", (int)(r0 == out));
    alignas(T) unsigned char tbuf[2 * sizeof(T)];
    T* t = reinterpret_cast<T*>(tbuf);
    T* r2 = std::ranges::uninitialized_fill_n(t, 2, T(8));
    std::printf("t=%d,%d ret=%ld\n", t[0].v, t[1].v, (long)(r2 - t));
    t[0].~T(); t[1].~T();
}
