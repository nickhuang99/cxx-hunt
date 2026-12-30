// 07-rvalue-references — positive penetrating case (N2118/N2844/CWG1138)
// Exercises: rvalue reference binding, move ctor / move assignment, std::move,
// std::forward (perfect forwarding), reference collapsing (T&& in a template),
// rvalue-ref-qualified member functions (C++11), std::vector moving elements,
// return of local by std::move.
#include <cstdio>
#include <utility>
#include <vector>
#include <string>

struct Buf {
    int n;
    int* p;
    Buf(int k) : n(k), p(new int[k]) { for (int i = 0; i < k; ++i) p[i] = i; }
    Buf(const Buf& o) : n(o.n), p(new int[o.n]) { for (int i = 0; i < n; ++i) p[i] = o.p[i]; std::printf("copy\n"); }
    Buf(Buf&& o) noexcept : n(o.n), p(o.p) { o.p = 0; o.n = 0; std::printf("move %d\n", n); }
    Buf& operator=(Buf&& o) noexcept { if (this != &o) { delete[] p; p = o.p; n = o.n; o.p = 0; o.n = 0; } return *this; }
    ~Buf() { delete[] p; }
    int& at(int i) & { return p[i]; }
    int at(int i) && { return p[i] * 10; }
};

template <class T> void sink(T&& t) { std::printf("sink %d\n", t.n); }
template <class T> T&& pass(T&& t) { return std::forward<T>(t); }

int main() {
    Buf a(3);
    a.at(1) = 99;
    Buf b(std::move(a));
    Buf c(2);
    c = std::move(b);
    std::printf("c %d %d %d\n", c.n, c.at(0), c.at(2));
    std::printf("rval-at %d\n", Buf(4).at(2));
    sink(c);
    sink(Buf(1));
    pass(c);
    std::vector<Buf> v;
    v.push_back(Buf(2));
    v.push_back(Buf(3));
    int& r = c.at(0);
    int&& rr = std::move(r);
    std::printf("rr %d\n", rr);
    return 0;
}
