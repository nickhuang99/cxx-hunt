// P0641R2 Type mismatch of defaulted special member functions (ISO C++20 [class.copy.ctor], [class.copy.assign])
#include <cstdio>
#include <utility>
struct A { A() = default; A(const A&) = default; A& operator=(const A&) = default; int x = 1; };
struct B {
    A a;
    B() = default;
    B(B&) { a.x = 100; }              // NOT a copy constructor (takes B&), it is an ordinary ctor
    B(const volatile B&) { a.x = 200; } // ctor taking const volatile
    B& operator=(B&) = default;       // P0641R2: assignment op with X& parameter (F2 has const X&, F1 may be X&)
    int y = 2;
};
struct W { int v = 3; W() = default; W(W&&) = default; W(const W&) = delete; };
int main() {
    B b; b.y = 9;
    B b2(b);                           // picks B(B&) -> a.x = 100
    std::printf("b2.x=%d b2.y=%d\n", b2.a.x, b2.y);
    const B cb{};
    B b3(cb);                          // picks B(const volatile B&)? no: B(B&) can't bind const -> const volatile ctor
    std::printf("b3.x=%d\n", b3.a.x);
    W w;
    W w2(std::move(w));                // defaulted move ctor W(W&&) = default
    std::printf("w2=%d\n", w2.v);
    return 0;
}
