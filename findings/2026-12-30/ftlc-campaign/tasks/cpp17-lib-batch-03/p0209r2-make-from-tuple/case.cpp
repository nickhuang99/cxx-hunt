// P0209R2 — std::make_from_tuple (C++17)
#include <tuple>
#include <utility>
#include <cstdio>
#include <string>

struct Point {
    int x, y;
    Point(int a, int b) : x(a), y(b) { std::printf("Point(%d,%d)\n", a, b); }
    Point(const Point& p) : x(p.x), y(p.y) { std::printf("copy\n"); }
};

struct Three {
    int a; std::string b; double c;
    Three(int a_, std::string b_, double c_) : a(a_), b(b_), c(c_) {}
};

int add(int a, int b) { return a + b; }

int main() {
    auto p = std::make_from_tuple<Point>(std::tuple<int, int>(3, 4));
    std::printf("%d %d\n", p.x, p.y);
    auto q = std::make_from_tuple<Point>(std::make_tuple(5, 6));
    std::printf("%d %d\n", q.x, q.y);
    auto t = std::make_from_tuple<Three>(std::make_tuple(1, std::string("hi"), 2.5));
    std::printf("%d %s %.1f\n", t.a, t.b.c_str(), t.c);
    // works with std::pair (tuple-like) as well, and with reference wrappers
    auto r = std::make_from_tuple<Point>(std::pair<int, int>(7, 8));
    std::printf("%d %d\n", r.x, r.y);
    // empty tuple -> default constructor
    struct D { int v; D() : v(9) { std::printf("D()\n"); } };
    auto d = std::make_from_tuple<D>(std::tuple<>());
    std::printf("%d\n", d.v);
    // remove_cvref_t<tuple<Ts...>> requirement: forwarding references in tuple lose refs,
    // so rvalue-only ctor args must be passed through std::tuple (not std::pair<int&,int&>)
    (void)add;
    return 0;
}
