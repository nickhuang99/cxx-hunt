// N3760 — [[deprecated]] attribute (C++14), with optional message.
#include <cstdio>

[[deprecated]] int old_fn() { return 1; }
[[deprecated("use new_fn instead")]] int old2() { return 2; }
struct [[deprecated]] OldType { int x; };
enum [[deprecated]] OldEnum { A = 5 };
struct S { [[deprecated]] int m; [[deprecated]] int f() { return 3; } };
[[deprecated("old alias")]] typedef int OldInt;

int main() {
    int r = 0;
    r += old_fn();
    r += old2();
    OldType o{4}; r += o.x;
    OldEnum e = A; r += (int)e;
    S s{}; r += s.m; r += s.f();
    OldInt oi = 6; r += oi;
    OldType* p = new OldType{7}; r += p->x; delete p;
    std::printf("r=%d\n", r);
    return 0;
}
