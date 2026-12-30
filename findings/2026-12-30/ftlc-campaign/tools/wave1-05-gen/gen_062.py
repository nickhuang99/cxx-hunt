from common import emit
B = "lib-062"
C = []
C.append(r'''#include <type_traits>
#include <numeric>
#include <iostream>
// named requirement NumericType: supports arithmetic; check addable/multipliable
template<class T> T sum(T a, T b) { return a + b; }
int main() {
  std::cout << sum(1, 2) << " " << sum(1.5, 2.5) << "\n";
  return (sum(1, 2) == 3) ? 0 : 1;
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
C.append(r'''#include <tuple>
#include <iostream>
int main() {
  std::tuple<int, char> t(1, 'x');
  bool a = std::tuple_size<decltype(t)>::value == 2;
  bool b = std::is_same<std::tuple_element<1, decltype(t)>::type, char>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
''')
C.append(r'''#include <utility>
#include <iostream>
int main() {
  std::pair<int, long> p(1, 2L);
  bool a = std::tuple_size<decltype(p)>::value == 2;
  bool b = std::is_same<std::tuple_element<0, decltype(p)>::type, int>::value;
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
''')
C.append(r'''#include <functional>
#include <iostream>
int f(int x); 
int main() {
  // is_bind_expression / is_placeholder on plain function and std::bind result
  bool a = std::is_bind_expression<decltype(std::bind(f, 1))>::value;
  bool b = std::is_bind_expression<int>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
int f(int x) { return x; }
''')
C.append(r'''#include <functional>
#include <iostream>
struct S { int m; };
int main() {
  using P1 = std::is_placeholder<std::decay<decltype(std::placeholders::_1)>::type>;
  using PB = std::is_placeholder<std::decay<decltype(std::placeholders::_2)>::type>;
  using N = std::is_placeholder<int>;
  bool ok = P1::value == 1 && PB::value == 2 && N::value == 0;
  std::cout << P1::value << PB::value << N::value << "\n";
  return ok ? 0 : 1;
}
''')
C.append(r'''#include <vector>
#include <iostream>
// named requirement: ValueSwappable
struct S { int v; S(int x) : v(x) {} S& operator=(const S&) = default; };
int main() {
  std::vector<int> v{1, 2};
  std::iter_swap(v.begin(), v.begin() + 1);
  std::cout << v[0] << v[1] << "\n";
  return (v[0] == 2 && v[1] == 1) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
// named requirement PODType
struct P { int a; int b; };
static_assert(std::is_pod<P>::value, "POD");
int main() {
  P p{1, 2};
  std::cout << p.a + p.b << " " << std::is_pod<P>::value << "\n";
  return (p.a == 1 && std::is_pod<P>::value) ? 0 : 1;
}
''')
C.append(r'''#include <iostream>
#include <cstdint>
// named requirement BitmaskType: | & ^ ~ on enum
enum class Mask : unsigned { Read = 1, Write = 2 };
constexpr Mask operator|(Mask a, Mask b) { return static_cast<Mask>(unsigned(a) | unsigned(b)); }
int main() {
  Mask m = Mask::Read | Mask::Write;
  std::cout << (unsigned(m) == 3) << "\n";
  return unsigned(m) == 3 ? 0 : 1;
}
''')
C.append(r'''#include <string>
#include <iostream>
// named requirement CharTraits: char_traits<char> members
int main() {
  bool a = std::char_traits<char>::length("abc") == 3;
  bool b = std::char_traits<char>::eq('a', 'a');
  bool c = std::char_traits<char>::lt('a', 'b');
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
''')
C.append(r'''#include <map>
#include <iostream>
// named requirement AssociativeContainer: key/value, find, iterate in order
int main() {
  std::map<int, int> m{{3, 1}, {1, 2}, {2, 3}};
  int prev = -1; bool sorted = true;
  for (auto& kv : m) { if (kv.first < prev) sorted = false; prev = kv.first; }
  std::cout << sorted << " " << m[2] << " " << (m.find(4) == m.end()) << "\n";
  return (sorted && m[2] == 3 && m.find(4) == m.end()) ? 0 : 1;
}
''')
C.append(r'''#include <utility>
#include <iostream>
// named requirement Swappable
int main() {
  int a = 1, b = 2;
  using std::swap; swap(a, b);
  std::cout << (a == 2 && b == 1) << "\n";
  return (a == 2 && b == 1) ? 0 : 1;
}
''')
C.append(r'''#include <iostream>
// named requirement CopyAssignable
struct S { int v; S() : v(0) {} explicit S(int x) : v(x) {} S& operator=(const S& o) { v = o.v; return *this; } };
int main() {
  S a(1), b(2);
  a = b;
  std::cout << a.v << "\n";
  return a.v == 2 ? 0 : 1;
}
''')
C.append(r'''#include <iostream>
#include <vector>
// named requirement DefaultConstructible: T(), T{} are valid and build a value
struct S { int v; S() : v(7) {} };
int main() {
  S s;
  std::vector<int> v;
  std::cout << s.v << " " << v.size() << "\n";
  return (s.v == 7 && v.size() == 0) ? 0 : 1;
}
''')
C.append(r'''#include <functional>
#include <iostream>
int add(int a, int b) { return a + b; }
int main() {
  auto b = std::bind(add, std::placeholders::_1, 10);
  auto r = b(5);
  std::cout << r << " " << (std::is_bind_expression<decltype(b)>::value) << "\n";
  return (r == 15) ? 0 : 1;
}
''')
C.append(r'''#include <functional>
#include <iostream>
int main() {
  int x = 5;
  std::reference_wrapper<int> r(x);
  r.get() = 10;
  std::ref(r.get()) += 1;
  std::cout << x << " " << r(x) << "\n";
  return x == 11 ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{3, 1, 3};
  std::cout << *s.begin() << *s.rbegin() << "\n";
  s.emplace(2);
  auto it = s.emplace(2);
  std::cout << s.size() << " " << *it << "\n";
  return (s.size() == 5 && *it == 2) ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{3, 1, 3};
  int first = *s.begin(), last = *s.rbegin();
  std::cout << first << last << " " << (s.begin() != s.end()) << "\n";
  return (first == 1 && last == 3) ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto it = s.end(); --it;
  auto rit = s.rend(); --rit;
  std::cout << *it << *rit << "\n";
  return (*it == 3 && *rit == 1) ? 0 : 1;
}
''')
C.append(r'''#include <set>
#include <iostream>
int main() {
  std::multiset<int> s{1, 2, 3};
  auto r = s.rbegin();
  int v = *r;
  ++r;
  int w = *r;
  std::cout << v << w << (s.rbegin() != s.rend()) << "\n";
  return (v == 3 && w == 2) ? 0 : 1;
}
''')
emit(B, C)
