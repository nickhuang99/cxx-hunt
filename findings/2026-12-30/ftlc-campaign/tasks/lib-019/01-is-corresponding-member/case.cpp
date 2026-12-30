#include <type_traits>
#include <cstdio>
struct Foo { int x; double d; };
struct Bar { int y; double z; };
struct Baz : Foo, Bar {};   // not standard-layout
int main() {
  printf("%d %d %d %d\n",
    (int)std::is_corresponding_member(&Foo::x, &Bar::y),
    (int)std::is_corresponding_member(&Foo::d, &Bar::z),
    (int)std::is_corresponding_member(&Baz::x, &Baz::y),
    (int)std::is_corresponding_member<Baz, Baz, int, int>(&Baz::x, &Baz::y));
  // swapped order / non-layout-compatible pair
  struct C { int a; };
  struct D { float b; };
  printf("%d %d\n",
    (int)std::is_corresponding_member(&Bar::y, &Foo::x),
    (int)std::is_corresponding_member(&C::a, &D::b));
}
