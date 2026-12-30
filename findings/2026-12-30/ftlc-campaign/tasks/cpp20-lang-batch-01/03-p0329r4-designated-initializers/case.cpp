// P0329R4 Designated initializers (ISO C++20 [dcl.init.aggr])
#include <cstdio>
struct P { int x; int y; };
struct Outer { P p; int z; };
struct WithDef { int a = 1; int b = 2; int c = 3; };
int main() {
    P p1{ .x = 1, .y = 2 };                 // in order
    P p2{ .y = 5 };                          // out of order? no: skips x -> x=0, y=5 is out-of-order if x follows; single ok
    P p3{ .x = 3 };                          // y value-initialized to 0
    Outer o{ .p = { .y = 9 }, .z = 4 };      // nested
    WithDef w{ .b = 20 };                    // default member initializers apply to non-designated
    std::printf("p1=%d,%d p2=%d,%d p3=%d,%d o=%d,%d,%d w=%d,%d,%d\n",
        p1.x, p1.y, p2.x, p2.y, p3.x, p3.y, o.p.x, o.p.y, o.z, w.a, w.b, w.c);
    int arr[2] = {1, 2}; (void)arr;
    return 0;
}
