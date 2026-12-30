// P0806R2 Deprecate implicit capture of this via [=] (C++20)
// [why] `[=]` used to implicitly capture `this`; C++20 deprecates that (the
// warning is a diagnostic, code stays valid; `[=, this]` is the explicit form).
#include <cstdio>
#include <memory>

struct S {
    int v = 21;
    auto make() { return [=] { return v; }; }        // deprecated implicit this
    auto make_explicit() { return [=, this] { return v; }; } // explicit
    auto make_star() { return [=, *this] { return v; }; }    // copy *this
};

int main() {
    S s;
    auto f1 = s.make();
    auto f2 = s.make_explicit();
    auto f3 = s.make_star();
    std::printf("%d %d %d\n", f1(), f2(), f3());
    return 0;
}
