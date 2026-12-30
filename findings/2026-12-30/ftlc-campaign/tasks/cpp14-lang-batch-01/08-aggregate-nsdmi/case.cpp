// N3653 — Aggregates with default member initializers (NSDMI), C++14:
// a class with NSDMI is still an aggregate and can be brace-initialized;
// omitted members use their default member initializer.
#include <cstdio>

struct S { int a = 1; int b; int c = a + 2; };
struct T { int x = 10; int y = 20; };
struct Nested { T t; int z = 5; };
struct WithArr { int arr[2] = {7, 8}; int k = 9; };

int main() {
    S s1{2, 3};
    S s2{2};
    S s3{};
    T t1{};
    T t2{7};
    T t3{7, 8};
    Nested n{{}, 9};
    Nested n2{};
    WithArr wa{};
    WithArr wa2{{1, 2}, 3};
    constexpr T ct{5, 6};
    static_assert(ct.x == 5 && ct.y == 6, "constexpr aggregate with NSDMI");
    std::printf("s1=%d,%d,%d s2=%d,%d,%d s3=%d,%d,%d t=%d,%d %d,%d %d,%d n=%d,%d,%d n2=%d,%d,%d wa=%d,%d,%d wa2=%d,%d,%d\n",
                s1.a, s1.b, s1.c, s2.a, s2.b, s2.c, s3.a, s3.b, s3.c,
                t1.x, t1.y, t2.x, t2.y, t3.x, t3.y,
                n.t.x, n.t.y, n.z, n2.t.x, n2.t.y, n2.z,
                wa.arr[0], wa.arr[1], wa.k, wa2.arr[0], wa2.arr[1], wa2.k);
    return 0;
}
