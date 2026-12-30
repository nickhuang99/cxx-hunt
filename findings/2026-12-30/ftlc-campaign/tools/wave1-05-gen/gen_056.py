from common import emit
B = "lib-056"
C = []
C.append(r'''#include <system_error>
#include <iostream>
int main() {
  std::error_code ec = std::make_error_code(std::errc::invalid_argument);
  std::error_condition c = ec.default_error_condition();
  std::cout << ec.value() << " " << (ec == c) << "\n";
  return (ec == c) ? 0 : 1;
}
''')
C.append(r'''#include <scoped_allocator>
#include <vector>
#include <string>
#include <iostream>
int main() {
  using A = std::scoped_allocator_adaptor<std::allocator<std::string>>;
  std::vector<std::string, A> v{A(std::allocator<std::string>())};
  v.emplace_back("x");
  std::cout << v[0] << "\n";
  return v[0] == "x" ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_same<int, int>::value;
  bool b = std::is_same<int, long>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
''')
C.append(r'''#include <ratio>
#include <iostream>
int main() {
  using R = std::ratio<2, 4>;
  std::cout << R::num << "/" << R::den << "\n";
  using S = std::ratio_add<std::ratio<1, 2>, std::ratio<1, 3>>;
  std::cout << S::num << "/" << S::den << "\n";
  return (R::num == 1 && R::den == 2 && S::num == 5 && S::den == 6) ? 0 : 1;
}
''')
C.append(r'''#include <tuple>
#include <string>
#include <iostream>
int main() {
  std::tuple<int, std::string, double> t(1, "ab", 2.5);
  int a; std::string s; double d;
  std::tie(a, s, d) = t;
  std::cout << a << s << d << " " << std::tuple_size<decltype(t)>::value << "\n";
  return (a == 1 && s == "ab" && d == 2.5 && std::tuple_size<decltype(t)>::value == 3) ? 0 : 1;
}
''')
C.append(r'''#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <iostream>
int main() {
  std::unordered_map<std::type_index, int> m;
  m[std::type_index(typeid(int))] = 1;
  m[std::type_index(typeid(double))] = 2;
  std::cout << m[std::type_index(typeid(int))] << m[std::type_index(typeid(double))] << "\n";
  return m.size() == 2 ? 0 : 1;
}
''')
C.append(r'''#include <array>
#include <algorithm>
#include <iostream>
int main() {
  std::array<int, 4> a{{3, 1, 4, 1}};
  std::sort(a.begin(), a.end());
  std::cout << a.size() << a.front() << a.back() << "\n";
  return (a.size() == 4 && a.front() == 1 && a.back() == 4) ? 0 : 1;
}
''')
C.append(r'''#include <forward_list>
#include <iostream>
int main() {
  std::forward_list<int> fl{1, 2, 3};
  fl.push_front(0);
  fl.insert_after(fl.begin(), 9);
  fl.remove(2);
  int n = 0; for (int x : fl) { (void)x; n++; }
  std::cout << n << " " << fl.front() << "\n";
  return (n == 4 && fl.front() == 0) ? 0 : 1;
}
''')
C.append(r'''#include <unordered_map>
#include <string>
#include <iostream>
int main() {
  std::unordered_map<std::string, int> m{{"a", 1}};
  m["b"] = 2;
  m.insert(std::make_pair("c", 3));
  m.erase("a");
  std::cout << m.size() << " " << m["b"] << " " << m.count("a") << "\n";
  return (m.size() == 2 && m["b"] == 2 && m.count("a") == 0) ? 0 : 1;
}
''')
C.append(r'''#include <unordered_set>
#include <iostream>
int main() {
  std::unordered_set<int> s{1, 2, 3};
  s.insert(2);
  s.erase(1);
  std::cout << s.size() << " " << s.count(2) << " " << s.count(1) << "\n";
  return (s.size() == 2 && s.count(2) == 1 && s.count(1) == 0) ? 0 : 1;
}
''')
C.append(r'''#include <cuchar>
#include <iostream>
int main() {
  const char* s = "A";
  char16_t c16;
  std::mbstate_t st{};
  std::mbrtoc16(&c16, s, 1, &st);
  char buf[8]; std::mbstate_t st2{};
  size_t n = std::c16rtomb(buf, c16, &st2);
  std::cout << (int)c16 << " " << (int)(unsigned char)buf[0] << " " << (n > 0) << "\n";
  return (c16 == u'A' && (unsigned char)buf[0] == 'A') ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <iostream>
int main() {
  std::regex re("a+");
  std::cout << std::regex_match(std::string("aaa"), re) << "\n";
  return std::regex_match(std::string("aaa"), re) ? 0 : 1;
}
''')
C.append(r'''#include <cfenv>
#include <iostream>
int main() {
  int old = std::fegetround();
  std::fesetround(FE_TOWARDZERO);
  volatile double a = 1.9, b = -0.5;
  double r = a + b;
  std::fesetround(old);
  std::cout << (std::fegetround() == old) << " " << (r == 1.4) << "\n";
  return (r == 1.4) ? 0 : 1;
}
''')
C.append(r'''#include <random>
#include <iostream>
int main() {
  std::mt19937 gen(42);
  std::uniform_int_distribution<int> dist(1, 6);
  int a = dist(gen), b = dist(gen);
  std::mt19937 gen2(42);
  bool same = (a == dist(gen2));
  std::normal_distribution<double> nd(0.0, 1.0);
  (void)nd;
  std::cout << same << "\n";
  return same ? 0 : 1;
}
''')
C.append(r'''#include <chrono>
#include <iostream>
int main() {
  std::chrono::seconds s(90);
  std::chrono::milliseconds ms = s;
  std::cout << ms.count() << " " << std::chrono::duration_cast<std::chrono::seconds>(ms).count() << "\n";
  return (ms.count() == 90000) ? 0 : 1;
}
''')
C.append(r'''#include <cinttypes>
#include <cstdint>
#include <iostream>
int main() {
  int64_t v = 123;
  std::cout << (int)PRId64[0] << " " << (v == INT64_C(123)) << "\n";
  return v == INT64_C(123) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<long long> a(1);
  a.fetch_add(2);
  std::cout << a.load() << " " << std::atomic_is_lock_free(&a) << "\n";
  return a.load() == 3 ? 0 : 1;
}
''')
C.append(r'''#include <condition_variable>
#include <iostream>
int main() {
  std::condition_variable cv;
  std::condition_variable_any cva;
  (void)cv; (void)cva;
  std::cout << "cv\n";
  return 0;
}
''')
C.append(r'''#include <future>
#include <iostream>
int main() {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  p.set_value(11);
  std::cout << f.get() << "\n";
  return 0;
}
''')
C.append(r'''#include <mutex>
#include <iostream>
int main() {
  std::mutex m;
  std::lock_guard<std::mutex> g(m);
  std::cout << "mutex\n";
  return 0;
}
''')
emit(B, C)
