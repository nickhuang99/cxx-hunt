// Correct output: 1 2 (r2 calls B::f of the new TB object, found through std::launder).
// clang++ -O3 -fstrict-vtable-pointers prints 1 1: std::launder(TB*) emits no launder.invariant.group,
// because Clang checks the fields of TB but not its base MB (which holds the dynamic member b).
#include <new>
extern "C" int printf(const char *, ...);
struct A { virtual int f() { return 1; } };
struct B : A { int f() override { return 2; } };
struct MA { A a; };
struct TA : MA {};
struct MB { B b; };
struct TB : MB {};
int main() {
  alignas(TB) unsigned char buf[sizeof(TB)];
  new (buf) TA;
  A *p1 = &std::launder(reinterpret_cast<TA *>(buf))->a;
  int r1 = p1->f();
  new (buf) TB;  // reuses the storage: the TA object ends (trivial destructor)
  A *p2 = &std::launder(reinterpret_cast<TB *>(buf))->b;
  int r2 = p2->f();
  printf("%d %d\n", r1, r2);
}
