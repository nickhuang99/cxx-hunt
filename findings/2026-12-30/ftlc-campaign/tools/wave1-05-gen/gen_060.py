from common import emit
B = "lib-060"
C = []
C.append(r'''#include <type_traits>
#include <iostream>
struct D : std::decay<int> { static_assert(std::is_same<std::decay<int&>::type, int>::value, "a"); };
int main() {
  bool a = std::is_same<std::decay<int[3]>::type, int*>::value;
  bool b = std::is_same<std::decay<const int&>::type, int>::value;
  bool c = std::is_same<std::decay<int(*)(int)>::type, int(*)(int)>::value;
  bool d = std::is_same<std::decay<int>::type, int>::value;
  std::cout << a << b << c << d << "\n";
  return (a && b && c && d) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int f(double) { return 0; }
int main() {
  using R = std::result_of<decltype(&f)(double)>::type;
  bool a = std::is_same<R, int>::value;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  using A = std::conditional<true, int, double>::type;
  using B = std::conditional<false, int, double>::type;
  bool a = std::is_same<A, int>::value && std::is_same<B, double>::value;
  std::cout << a << "\n";
  return a ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  using C = std::common_type<int, double>::type;
  using D = std::common_type<int, long, char>::type;
  bool a = std::is_same<C, double>::value;
  bool b = std::is_same<D, long>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
enum class E : unsigned char { A, B };
enum class F : int { X };
int main() {
  bool a = std::is_same<std::underlying_type<E>::type, unsigned char>::value;
  bool b = std::is_same<std::underlying_type<F>::type, int>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
template<typename T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
int f(T x) { return 1; }
template<typename T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
int f(T x) { return 2; }
int main() {
  std::cout << f(1) << f(1.0) << "\n";
  return (f(1) == 1 && f(1.0) == 2) ? 0 : 1;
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
C.append(r'''#include <exception>
#include <iostream>
int main() {
  std::exception_ptr ep;
  std::exception_ptr ep2 = std::make_exception_ptr(42);
  std::cout << (ep == nullptr) << " " << (bool)ep2 << "\n";
  return (ep == nullptr && (bool)ep2) ? 0 : 1;
}
''')
C.append(r'''#include <exception>
#include <iostream>
int main() {
  std::exception_ptr e = std::make_exception_ptr(42);
  try { std::rethrow_exception(e); }
  catch (int v) { std::cout << v << "\n"; return v == 42 ? 0 : 1; }
  return 1;
}
''')
C.append(r'''#include <exception>
#include <iostream>
int main() {
  std::exception_ptr none = std::current_exception();
  try { throw 7; }
  catch (...) {
    std::exception_ptr e = std::current_exception();
    std::cout << (none == nullptr) << " " << (bool)e << "\n";
    return (none == nullptr && e) ? 0 : 1;
  }
  return 1;
}
''')
C.append(r'''#include <exception>
#include <iostream>
int main() {
  std::exception_ptr e = std::make_exception_ptr(5);
  try { std::rethrow_exception(e); }
  catch (int v) { std::cout << v << "\n"; return v == 5 ? 0 : 1; }
  return 1;
}
''')
C.append(r'''#include <exception>
#include <iostream>
struct E : std::nested_exception { E() = default; };
int main() {
  E e;
  std::exception_ptr p = e.nested_ptr();
  bool ok = (p == nullptr);
  std::cout << ok << "\n";
  return ok ? 0 : 1;
}
''')
C.append(r'''#include <exception>
#include <stdexcept>
#include <iostream>
int main() {
  try {
    try { throw std::runtime_error("inner"); }
    catch (...) { std::throw_with_nested(std::runtime_error("outer")); }
  } catch (const std::nested_exception& ne) {
    try { ne.rethrow_nested(); }
    catch (const std::runtime_error& in) { std::cout << in.what() << "\n"; return 0; }
  }
  return 1;
}
''')
C.append(r'''#include <exception>
#include <stdexcept>
#include <iostream>
int main() {
  int r = 0;
  try { std::rethrow_if_nested(std::runtime_error("plain")); r = 0; }
  catch (...) { r = 1; }
  std::cout << r << "\n";
  return r == 0 ? 0 : 1;
}
''')
C.append(r'''#include <exception>
#include <iostream>
int main() {
  std::terminate_handler h = std::get_terminate();
  std::set_terminate(h);
  std::cout << (std::get_terminate() == h) << "\n";
  return std::get_terminate() == h ? 0 : 1;
}
''')
C.append(r'''#include <system_error>
#include <iostream>
int main() {
  const std::error_category& c = std::generic_category();
  bool a = c.name() != nullptr;
  bool eq = (c == std::generic_category());
  bool ne = (c != std::system_category());
  std::cout << a << eq << ne << "\n";
  return (a && eq && ne) ? 0 : 1;
}
''')
C.append(r'''#include <system_error>
#include <iostream>
int main() {
  const std::error_category& c = std::generic_category();
  const std::error_category& s = std::system_category();
  std::cout << c.name() << " " << s.name() << "\n";
  return (c != s) ? 0 : 1;
}
''')
C.append(r'''#include <system_error>
#include <iostream>
int main() {
  const std::error_category& s = std::system_category();
  std::error_code ec(2, s);
  std::cout << (ec.category() == s) << " " << (ec.value() == 2) << " " << !ec.message().empty() << "\n";
  return (ec.category() == s && ec.value() == 2 && !ec.message().empty()) ? 0 : 1;
}
''')
C.append(r'''#include <system_error>
#include <iostream>
int main() {
  std::error_condition c = std::make_error_condition(std::errc::timeout);
  bool a = (c == std::errc::timeout);
  bool b = c.message().size() > 0;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
''')
C.append(r'''#include <system_error>
#include <iostream>
int main() {
  std::errc e = std::errc::timed_out;
  std::error_condition c(e);
  std::cout << (e == std::errc::timed_out) << " " << (c == std::errc::timed_out) << "\n";
  return c == std::errc::timed_out ? 0 : 1;
}
''')
emit(B, C)
