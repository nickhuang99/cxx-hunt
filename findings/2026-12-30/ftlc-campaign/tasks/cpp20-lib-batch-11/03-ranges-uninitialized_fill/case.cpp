// 03-ranges-uninitialized_fill — std::ranges::uninitialized_fill (C++20, P0896R4)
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
    alignas(std::string) unsigned char buf[4 * sizeof(std::string)];
    std::string* out = reinterpret_cast<std::string*>(buf);
    std::ranges::uninitialized_fill(out, out + 4, std::string("xy"));
    for (int i = 0; i < 4; ++i) std::printf("s%d=%s ", i, out[i].c_str());
    std::printf("\n");
    for (int i = 0; i < 4; ++i) std::destroy_at(out + i);
    // boundary: empty range (first == last) constructs nothing
    alignas(T) unsigned char tbuf[2 * sizeof(T)];
    T* t = reinterpret_cast<T*>(tbuf);
    std::ranges::uninitialized_fill(t, t, T(9));
    std::printf("empty_ok=1\n");
    // non-trivial class
    std::ranges::uninitialized_fill(t, t + 2, T(7));
    std::printf("t0=%d t1=%d\n", t[0].v, t[1].v);
    t[0].~T(); t[1].~T();
}
