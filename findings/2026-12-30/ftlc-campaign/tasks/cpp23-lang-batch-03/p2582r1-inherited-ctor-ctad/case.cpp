// P2582R1 Class template argument deduction from inherited constructors
#include <cstdio>
template<class T> struct B { T v; B(T x): v(x) {} };
template<class T> struct D : B<T> { using B<T>::B; };
// With P2582, D d(42) deduces D<int> from B's constructor via inherited ctor guide.
int main() {
  D d(42);            // D<int>
  std::printf("%d\n", d.v);
  D e(3.5);
  std::printf("%.1f\n", e.v);
}
