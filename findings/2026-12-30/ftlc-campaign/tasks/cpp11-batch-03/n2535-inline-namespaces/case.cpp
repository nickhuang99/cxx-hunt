#include <cstdio>
namespace Lib {
  inline namespace v1 {
    struct S { int x; };
    int f() { return 1; }
    int tag = 10;
  }
  namespace v2 { int f() { return 2; } }
  namespace v2 { int tag2 = 20; }
}
namespace A { inline namespace B { struct T { int y; }; } }
namespace A { struct U { T t; }; }   // T visible via inline B
namespace C { namespace D { inline namespace E { int g() { return 42; } } } }
int main(){
  printf("f=%d x=%d tag=%d\n", Lib::f(), Lib::S{3}.x, Lib::tag);
  printf("tag2=%d\n", Lib::v2::tag2);
  printf("f2=%d\n", Lib::v2::f());     // qualified into inline namespace still works
  A::U u; u.t.y = 7; printf("y=%d\n", u.t.y);
  printf("g=%d\n", C::D::g());
  C::D::E::g(); printf("g3=%d\n", C::D::E::g());
  // address of same entity via two paths
  printf("same=%d\n", &Lib::f == &Lib::v1::f);
  return 0;
}
