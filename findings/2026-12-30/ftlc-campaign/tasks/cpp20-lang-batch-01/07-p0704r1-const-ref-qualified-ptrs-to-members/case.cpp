// P0704R1 const&-qualified pointers to members (ISO C++20 [dcl.mptr])
#include <cstdio>
struct S {
    int v = 5;
    int get() const & { return v; }
    int rget() & { return v * 2; }
    int moveget() && { return v * 3; }
};
int main() {
    int (S::*p1)() const & = &S::get;      // was ill-formed before C++20 (P0704R1)
    int (S::*p2)() & = &S::rget;
    int (S::*p3)() && = &S::moveget;
    S s;
    const S& cs = s;
    std::printf("p1=%d p2=%d p3=%d\n", (cs.*p1)(), (s.*p2)(), (S{ }.*p3)());
    return 0;
}
