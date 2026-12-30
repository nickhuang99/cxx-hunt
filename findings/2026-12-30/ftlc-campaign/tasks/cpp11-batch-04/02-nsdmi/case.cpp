// 02-nsdmi — positive penetrating case (N2756, -std=c++11 [class.base.init])
// Exercises: default member initializer used by default ctor, ctor-init-list override,
// NSDMI referencing an earlier member, array NSDMI via brace-or-equal-initializer,
// NSDMI in copy/move ctor, value-init vs default-init, NSDMI with template/const.
#include <cstdio>
#include <string>

struct S {
    int a = 5;
    int b = a + 1;          // referencing earlier member (allowed in NSDMI)
    const char* s = "init";
    double d{2.5};          // brace form
    S() {}
    S(int x) : a(x) {}      // explicit init overrides NSDMI; b still uses a(x)
    S(int x, int y) : b(y) {}
};

struct Arr {
    int xs[3] = {1, 2, 3};  // brace-or-equal-initializer for array
    std::string name = "arr";
};

struct NoUserCtor {
    int x = 7;
    int y = 9;
};

template <class T>
struct Box {
    T v = T();
    T w = T(3);
};

int main() {
    S s0;
    S s1(10);
    S s2(1, 20);
    S s3 = s1;              // copy: NSDMI-derived members copied
    Arr ar;
    NoUserCtor a0;          // default-init
    NoUserCtor a1{};        // value-init
    NoUserCtor a2 = NoUserCtor();
    Box<int> bi;
    Box<double> bd;
    std::printf("s0 %d %d %s %.1f s1 %d %d s2 %d %d s3 %d %d arr %d %d %d %s a %d %d %d %d %d %d bi %d %d bd %.1f %.1f\n",
                s0.a, s0.b, s0.s, s0.d, s1.a, s1.b, s2.a, s2.b, s3.a, s3.b,
                ar.xs[0], ar.xs[1], ar.xs[2], ar.name.c_str(),
                a0.x, a0.y, a1.x, a1.y, a2.x, a2.y, bi.v, bi.w, bd.v, bd.w);
    return 0;
}
