#include <cstdio>
struct B { virtual void f() noexcept {} virtual ~B() {} };
struct D : B { void f() noexcept override { std::printf("D\n"); } };
int main(){ D d; B* b=&d; b->f(); return 0; }
