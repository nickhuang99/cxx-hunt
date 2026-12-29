// N4230: Nested namespace definition (C++17)
// [namespace.def]: namespace A::B::C { ... } == namespace A { namespace B { namespace C { ... } } }
#include <cstdio>
namespace A::B::C {
  int x = 1;
  namespace D { int y = 2; }
}
namespace A::B { int z = C::x + C::D::y; }
namespace A::B::C { int w = 10; }   // reopening a nested namespace
namespace A { namespace B { namespace E { int q = 100; } } }
int main(){
  std::printf("%d %d %d %d\n", A::B::C::x, A::B::C::D::y, A::B::z, A::B::C::w + A::B::E::q);
  return 0;
}
