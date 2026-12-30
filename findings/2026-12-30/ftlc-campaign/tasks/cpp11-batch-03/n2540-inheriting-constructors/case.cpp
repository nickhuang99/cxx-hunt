#include <cstdio>
struct Base {
  int v;
  explicit Base(int i) : v(i) {}
  Base(int a, int b) : v(a*10+b) {}
  Base(const Base&) = default;
};
struct Derived : Base {
  using Base::Base;      // inheriting constructors
  int extra = 5;
};
struct Derived2 : Base {
  using Base::Base;
  // default ctor still implicitly declared? No: Base has no default ctor -> Derived2 has no default ctor
};
struct D3 : Derived {
  using Derived::Derived;
};
int main(){
  Derived d1(7); Derived d2(2,3);
  printf("d1=%d d2=%d extra=%d\n", d1.v, d2.v, d1.extra);
  Derived2 e(9); printf("e=%d\n", e.v);
  D3 f(1,2); printf("f=%d\n", f.v);
  Derived copy(d1); printf("copy=%d\n", copy.v);
  // inherited ctor is not a user-declared default ctor; aggregate-ness check
  Derived arr[2] = { Derived(1), Derived(2) };
  printf("arr=%d,%d\n", arr[0].v, arr[1].v);
  return 0;
}
