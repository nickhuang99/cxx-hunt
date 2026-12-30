#include <new>
#include <cstdio>
#include <cstring>
#include <type_traits>
struct X { const int n; int m; };
struct Y { int a; };
int main(){
  // std::launder: a const member object is placement-new'd in the same storage; the
  // pointer returned by launder must name the NEW object ([ptr.launder]).
  alignas(X) unsigned char buf[sizeof(X)];
  X* p = new (&buf) X{1, 2};
  printf("before=%d %d\n", p->n, p->m);
  p->~X();
  X* q = new (&buf) X{7, 9};
  X* l = std::launder(q);
  printf("launder=%d %d same=%d\n", l->n, l->m, (int)(l == q));
  // constexpr static_assert on the function being constexpr? (C++17: launder is constexpr noexcept)
  static_assert(noexcept(std::launder(p)), "launder noexcept");
  static_assert(std::is_same<decltype(std::launder(p)), X*>::value, "launder returns T*");
  // pointer to a nested member whose type differs in cv: launder<const X>(...)
  const X* cq = std::launder(p);
  printf("const_launder=%d\n", cq->n);
  // launder on a trivially copyable object keeps the same address and value
  alignas(Y) unsigned char ybuf[sizeof(Y)];
  Y* yp = new (&ybuf) Y{42};
  Y* yl = std::launder(yp);
  printf("y=%d same=%d\n", yl->a, (int)(yl == yp));
  yp->~Y();
  return 0;
}
