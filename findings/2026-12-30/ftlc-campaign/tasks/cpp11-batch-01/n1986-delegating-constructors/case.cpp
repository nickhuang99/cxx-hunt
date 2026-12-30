// N1986: Delegating constructors (C++11)
// Why: C++98 forced every constructor to repeat the init list of the "main"
// constructor; C++11 lets a ctor call another ctor of the same class in its
// mem-initializer list ([class.base.init]).
#include <cstdio>
#include <cstring>
struct S {
  int a; char buf[8]; int b;
  S() : S(1, "x", 2) {}                 // delegate
  S(int a_) : S(a_, "y", 3) {}          // delegate again
  S(int a_, const char* s, int b_) : a(a_), b(b_) { std::strncpy(buf, s, sizeof buf - 1); buf[sizeof buf - 1] = 0; }
};
struct T {
  int n;
  T() : T(10) {}
  explicit T(int k) : n(k) { ++n; }
};
int main(){
  S s1; S s2(7); S s3(4, "zz", 9);
  std::printf("%d %s %d | %d %s %d | %d %s %d | %d\n", s1.a, s1.buf, s1.b, s2.a, s2.buf, s2.b, s3.a, s3.buf, s3.b, T().n);
  return 0;
}
