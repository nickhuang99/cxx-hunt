#include <cstdio>
struct B { virtual int f() const { return 1; } };
struct D : B { int f() const final { return 2; } };
template <class T> struct S final : B { int f() const override { return 3; } };
int main(){ D d; S<int> s; B* p = &d; B* q = &s;
  printf("%d %d %d %d\n", p->f(), q->f(), (int)__is_final(S<int>), (int)__is_final(D)); }
