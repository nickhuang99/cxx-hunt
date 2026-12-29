// P0018R3: Lambda capture of *this (C++17)
// [*this] captures a copy of the enclosing object (by value), so the closure
// does not dangle when the original object is gone or modified.
#include <cstdio>

struct X {
    int v = 10;
    auto by_value() { return [*this] { return v; }; }
    auto by_this()  { return [this] { return v; }; }
    auto mut_copy() { return [*this]() mutable { return ++v; }; }
};

int main() {
    X x;
    x.v = 42;
    auto f = x.by_value();     // copy of x at v=42
    auto g = x.by_this();      // pointer to x
    auto m = x.mut_copy();     // mutable copy at v=42
    x.v = 99;
    std::printf("value=%d this=%d\n", f(), g());
    int m1 = m(); int m2 = m();
    std::printf("mut=%d,%d\n", m1, m2);
    // outliving the original object:
    auto make = [](int v) { X tmp; tmp.v = v; return tmp.by_value(); };
    auto live = make(7);
    std::printf("outlives=%d\n", live());
    return 0;
}
