#include <type_traits>
#include <cstdio>

// N3669: in C++11 a constexpr member function was implicitly const; in C++14 it is not.
// A constexpr member function may now be non-const and may mutate the object
// (C++14 relaxed constexpr, N3652).
struct Counter {
    int x = 1;
    constexpr int get() { return x; }       // non-const constexpr member
    constexpr int bump() { return ++x; }    // mutation inside constexpr member
    constexpr int cref() const { return x; }
};

constexpr int f() {
    Counter c;
    c.bump();
    c.bump();
    return c.get();
}

int main() {
    // the type of &S::get is int (S::*)() -- NOT int (S::*)() const
    static_assert(std::is_same<decltype(&Counter::get), int (Counter::*)()>::value,
                  "N3669: constexpr member must not be implicitly const");
    static_assert(std::is_same<decltype(&Counter::cref), int (Counter::*)() const>::value,
                  "const member stays const");
    Counter c;
    int (Counter::*p)() = &Counter::get;
    constexpr int fv = f();
    int viap = (c.*p)();
    int bv = c.bump();
    int cx = c.x;
    std::printf("f=%d via_ptr=%d bump=%d c.x=%d\n", fv, viap, bv, cx);
    constexpr Counter cc{};
    std::printf("cc.cref=%d\n", cc.cref());
    return 0;
}
