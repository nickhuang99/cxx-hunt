from common import emit
B = "lib-059"
C = []
C.append(r'''#include <type_traits>
#include <iostream>
struct D { ~D() = default; };
struct ND { ~ND() = delete; };
int main() {
  bool a = std::is_destructible<D>::value;
  bool b = std::is_destructible<ND>::value;
  bool c = std::is_destructible<int&>::value;
  bool d = std::is_destructible<D&>::value;
  std::cout << a << b << c << d << "\n";
  return (a && !b && c && d) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct V { virtual ~V() {} };
struct NV { ~NV() {} };
int main() {
  bool a = std::has_virtual_destructor<V>::value;
  bool b = std::has_virtual_destructor<NV>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<int, int>::value;
  bool b = std::is_same<int, const int>::value;
  bool c = std::is_same_v<int, int>;
  std::cout << a << b << c << "\n";
  return (a && !b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct B {}; struct D : B {}; struct X {};
int main() {
  bool a = std::is_convertible<D*, B*>::value;
  bool b = std::is_convertible<B*, D*>::value;
  bool c = std::is_convertible<int, double>::value;
  bool d = std::is_convertible<X, int>::value;
  std::cout << a << b << c << d << "\n";
  return (a && !b && c && !d) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct B {}; struct D : B {}; struct X {};
int main() {
  bool a = std::is_base_of<B, D>::value;
  bool b = std::is_base_of<D, B>::value;
  bool c = std::is_base_of<B, X>::value;
  std::cout << a << b << c << "\n";
  return (a && !b && !c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct alignas(16) A { char c; };
int main() {
  bool a = std::alignment_of<A>::value == 16;
  bool b = std::alignment_of<char>::value == 1;
  bool c = std::alignment_of<A>::value == alignof(A);
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  int arr[10][5];
  bool a = std::rank<int>::value == 0;
  bool b = std::rank<int[]>::value == 1;
  bool c = std::rank<decltype(arr)>::value == 2;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::extent<int>::value == 0;
  bool b = std::extent<int[7]>::value == 7;
  bool c = std::extent<int[][4], 1>::value == 4;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::remove_cv<const volatile int>::type, int>::value;
  bool b = std::is_same<std::remove_cv<int>::type, int>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::add_cv<int>::type, const volatile int>::value;
  bool b = std::is_same<std::add_const<int>::type, const int>::value;
  bool c = std::is_same<std::add_volatile<int>::type, volatile int>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::make_signed<unsigned int>::type, int>::value;
  bool b = std::is_same<std::make_signed<char>::type, signed char>::value;
  bool c = std::is_same<std::make_signed<int>::type, int>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::make_unsigned<int>::type, unsigned int>::value;
  bool b = std::is_same<std::make_unsigned<unsigned>::type, unsigned>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::remove_reference<int&>::type, int>::value;
  bool b = std::is_same<std::remove_reference<int&&>::type, int>::value;
  bool c = std::is_same<std::remove_reference<int>::type, int>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::add_lvalue_reference<int>::type, int&>::value;
  bool b = std::is_same<std::add_lvalue_reference<int&>::type, int&>::value;
  bool c = std::is_same<std::add_lvalue_reference<void>::type, void>::value;
  bool d = std::is_same<std::add_rvalue_reference<int>::type, int&&>::value;
  bool e = std::is_same<std::add_rvalue_reference<int&>::type, int&>::value;
  std::cout << a << b << c << d << e << "\n";
  return (a && b && c && d && e) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::remove_pointer<int*>::type, int>::value;
  bool b = std::is_same<std::remove_pointer<int>::type, int>::value;
  bool c = std::is_same<std::remove_pointer<void(*)()>::type, void()>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::add_pointer<int>::type, int*>::value;
  bool b = std::is_same<std::add_pointer<int&>::type, int*>::value;
  bool c = std::is_same<std::add_pointer<void>::type, void*>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::remove_extent<int[5]>::type, int>::value;
  bool b = std::is_same<std::remove_extent<int[5][3]>::type, int[3]>::value;
  bool c = std::is_same<std::remove_extent<int>::type, int>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<std::remove_all_extents<int[5][3]>::type, int>::value;
  bool b = std::is_same<std::remove_all_extents<int[5]>::type, int>::value;
  bool c = std::is_same<std::remove_all_extents<int>::type, int>::value;
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  std::aligned_storage<sizeof(double), alignof(double)>::type buf;
  double* p = new (&buf) double(2.5);
  double v = *p;
  std::cout << v << " " << sizeof(buf) << "\n";
  return (v == 2.5 && sizeof(buf) >= sizeof(double)) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  std::aligned_union<0, char, double>::type u;
  double* p = new (&u) double(1.5);
  std::cout << *p << " " << alignof(decltype(u)) << "\n";
  return (*p == 1.5) ? 0 : 1;
}
''')
emit(B, C)
