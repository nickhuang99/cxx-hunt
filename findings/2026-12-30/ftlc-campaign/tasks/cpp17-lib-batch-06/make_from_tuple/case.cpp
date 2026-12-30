// std::make_from_tuple (P0209R2) — C++17: 用 tuple-like 构造对象。
#include <tuple>
#include <utility>
#include <cstdio>
#include <string>
#include <array>

struct Point {
    int x, y;
    Point(int a, int b) : x(a), y(b) { std::printf("Point(%d,%d)\n", a, b); }
    Point(const Point& p) : x(p.x), y(p.y) { std::printf("copy\n"); }
};

struct Three {
    int a; std::string b; double c;
    Three(int a_, std::string b_, double c_) : a(a_), b(b_), c(c_) {}
};

int main() {
    auto p = std::make_from_tuple<Point>(std::tuple<int,int>(3,4));
    std::printf("%d %d\n", p.x, p.y);
    auto q = std::make_from_tuple<Point>(std::make_tuple(5,6));
    std::printf("%d %d\n", q.x, q.y);
    auto t = std::make_from_tuple<Three>(std::make_tuple(1, std::string("hi"), 2.5));
    std::printf("%d %s %.1f\n", t.a, t.b.c_str(), t.c);
    auto r = std::make_from_tuple<Point>(std::pair<int,int>(7,8));
    std::printf("%d %d\n", r.x, r.y);
    // 空 tuple -> 默认构造
    struct Default { int d; Default() : d(-1) { std::printf("default\n"); } };
    auto d = std::make_from_tuple<Default>(std::tuple<>{});
    std::printf("d=%d\n", d.d);
    // array 也可作 tuple-like: 3 个 int 构造一个聚合 holder
    struct Arr3 { int a, b, c; Arr3(int x, int y, int z) : a(x), b(y), c(z) {} };
    auto ar = std::make_from_tuple<Arr3>(std::array<int,3>{1, 2, 3});
    std::printf("ar=%d,%d,%d\n", ar.a, ar.b, ar.c);
    // 引用语义: 通过 tie 传引用
    int x = 5;
    struct Inc { int& r; Inc(int& rr) : r(rr) { r++; } };
    auto inc = std::make_from_tuple<Inc>(std::tie(x));
    std::printf("x=%d inc.r=%d\n", x, inc.r);
    // move-only 类型
    auto mo = std::make_from_tuple<std::string>(std::make_tuple(std::string("moved")));
    std::printf("mo=%s\n", mo.c_str());
    return 0;
}
