#include <utility>
#include <cstdio>
struct S {
    int v;
    S(int x) : v(x) {}
    S(S&& o) : v(o.v) { o.v = -1; }
    S& operator=(S&& o) { v = o.v; o.v = -1; return *this; }
    S(const S&) = delete;
    S& operator=(const S&) = delete;
};
int main() {
    S a(1), b(2);
    std::swap(a, b);
    std::printf("a=%d b=%d\n", a.v, b.v);
    return 0;
}
