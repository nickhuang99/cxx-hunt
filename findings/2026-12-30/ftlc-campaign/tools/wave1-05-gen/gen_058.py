from common import emit
B = "lib-058"
C = []
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  static_assert(std::is_const<const int>::value, "c");
  static_assert(!std::is_const<int>::value, "nc");
  std::cout << std::is_const<const int>::value << std::is_const<int>::value << "\n";
  return 0;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  static_assert(std::is_volatile<volatile int>::value, "v");
  static_assert(!std::is_volatile<int>::value, "nv");
  std::cout << std::is_volatile<volatile int>::value << std::is_volatile<int>::value << "\n";
  return 0;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct E {};
struct NE { int x; };
int main() {
  std::cout << std::is_empty<E>::value << std::is_empty<NE>::value << "\n";
  return (std::is_empty<E>::value && !std::is_empty<NE>::value) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct P { virtual void f() {} };
struct NP { void f() {} };
int main() {
  std::cout << std::is_polymorphic<P>::value << std::is_polymorphic<NP>::value << "\n";
  return (std::is_polymorphic<P>::value && !std::is_polymorphic<NP>::value) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct A { virtual void f() = 0; };
struct B { virtual void f() {} };
int main() {
  std::cout << std::is_abstract<A>::value << std::is_abstract<B>::value << "\n";
  return (std::is_abstract<A>::value && !std::is_abstract<B>::value) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct Tr { int x; };
struct NTr { NTr() {} int x; };
int main() {
  std::cout << std::is_trivial<Tr>::value << std::is_trivial<NTr>::value << "\n";
  return (std::is_trivial<Tr>::value && !std::is_trivial<NTr>::value) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct TC { int x; };
struct NTC { virtual void f() {} };
int main() {
  std::cout << std::is_trivially_copyable<TC>::value << std::is_trivially_copyable<NTC>::value << "\n";
  return (std::is_trivially_copyable<TC>::value && !std::is_trivially_copyable<NTC>::value) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct SL { int a; int b; };
struct NSL { int a; private: int b; public: int c; };
int main() {
  std::cout << std::is_standard_layout<SL>::value << std::is_standard_layout<NSL>::value << "\n";
  return (std::is_standard_layout<SL>::value && !std::is_standard_layout<NSL>::value) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct L { constexpr L() : x(1) {} int x; };
struct NL { NL() {} int x; };
int main() {
  std::cout << std::is_literal_type<L>::value << std::is_literal_type<NL>::value << "\n";
  return (std::is_literal_type<L>::value && !std::is_literal_type<NL>::value) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct POD { int a; double b; };
struct NP { POD() {} int a; };
int main() {
  std::cout << std::is_pod<POD>::value << std::is_pod<NP>::value << "\n";
  return (std::is_pod<POD>::value && !std::is_pod<NP>::value) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_signed<int>::value, b = std::is_signed<float>::value, c = std::is_signed<unsigned>::value;
  std::cout << a << b << c << "\n";
  return (a && b && !c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_unsigned<unsigned>::value, b = std::is_unsigned<int>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
template<int N> struct Fac { static constexpr int value = N * Fac<N-1>::value; };
template<> struct Fac<0> { static constexpr int value = 1; };
int main() {
  std::integral_constant<int, 42> c;
  typedef std::integral_constant<bool, true> bt;
  std::cout << c.value << " " << c() << " " << bt::value << " " << Fac<5>::value << "\n";
  return (c.value == 42 && Fac<5>::value == 120) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct S { S(int) {} };
int main() {
  bool a = std::is_constructible<S, int>::value;
  bool b = std::is_constructible<S, double>::value;
  bool c = std::is_default_constructible<S>::value;
  std::cout << a << b << c << "\n";
  return (a && b && !c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct D { D() = default; };
struct ND { explicit ND(int) {} };
int main() {
  std::cout << std::is_default_constructible<D>::value << std::is_default_constructible<ND>::value << "\n";
  return (std::is_default_constructible<D>::value && !std::is_default_constructible<ND>::value) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
#include <memory>
struct Cop { Cop(const Cop&) = default; };
struct NCop { NCop(const NCop&) = delete; };
int main() {
  bool a = std::is_copy_constructible<Cop>::value;
  bool b = std::is_copy_constructible<NCop>::value;
  bool c = std::is_copy_constructible<std::unique_ptr<int>>::value;
  std::cout << a << b << c << "\n";
  return (a && !b && !c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
#include <memory>
struct Mov { Mov(Mov&&) = default; Mov& operator=(Mov&&) = default; };
int main() {
  bool a = std::is_move_constructible<Mov>::value;
  bool b = std::is_move_constructible<std::unique_ptr<int>>::value;
  bool c = std::is_move_constructible<Mov&>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct S { S& operator=(int) { return *this; } };
int main() {
  bool a = std::is_assignable<S&, int>::value;
  bool b = std::is_assignable<int&, int>::value;
  bool c = std::is_assignable<const int&, int>::value;
  std::cout << a << b << c << "\n";
  return (a && b && !c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct S { S& operator=(const S&) = default; };
int main() {
  bool a = std::is_copy_assignable<S>::value;
  bool b = std::is_copy_assignable<const S>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct S { S& operator=(S&&) = default; S& operator=(const S&) = delete; };
struct T { T& operator=(const T&) = default; };
int main() {
  bool a = std::is_move_assignable<S>::value;
  bool b = std::is_move_assignable<T>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
''')
emit(B, C)
