#include <cstdio>
#include <new>
#include <string>
struct A { int a; A():a(1){} ~A(){} };
struct B { double d; B():d(2.0){} ~B(){} };
struct U {
  enum Kind { KA, KB, KS } kind;
  union {           // unrestricted: non-trivial members get construction/destruction on demand
    A a; B b; std::string s;
  };
  U(): kind(KA) { new (&a) A(); }
  U(const U&) = delete;
  ~U(){ if (kind==KS) s.~basic_string(); else if (kind==KB) b.~B(); else a.~A(); }
  void setS(const char* p){ new (&s) std::string(p); kind = KS; }
};
int main(){
  U u; printf("a=%d\n", u.a.a);
  U v; v.kind = U::KB; new (&v.b) B(); printf("d=%.1f\n", v.b.d);
  U w; w.setS("hello"); printf("s=%s\n", w.s.c_str());
  // union in a class with non-trivial member and default member initializer
  struct V { int n = 3; union { int i; float f; }; };
  V vv; printf("n=%d\n", vv.n);
  return 0;
}
