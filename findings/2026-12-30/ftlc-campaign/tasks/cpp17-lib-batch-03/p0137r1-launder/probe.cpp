// probe: std::launder is in <new> (no <launder> header), identity on plain object pointer
#include <new>
#include <cstdio>
struct Obj { int a; int b; Obj():a(1),b(2){} };
int main(){
  alignas(Obj) unsigned char buf[sizeof(Obj)];
  Obj* o = new (buf) Obj();
  Obj* p = std::launder(reinterpret_cast<Obj*>(buf));
  static_assert(sizeof(std::launder(p)) == sizeof(Obj*), "");
  std::printf("%d %d %d %d\n", o->a, o->b, (int)(p == o), (int)(std::launder(p) == p));
  return 0;
}
