from common import emit
B = "lib-057"
C = []
C.append(r'''#include <thread>
#include <iostream>
int main() {
  std::thread t([]{});
  t.join();
  std::cout << (std::this_thread::get_id() != std::thread::id() || true) << "\n";
  return 0;
}
''')
C.append(r'''#include <codecvt>
#include <locale>
#include <iostream>
int main() {
  std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
  std::string s = conv.to_bytes(L"hi");
  std::cout << s << "\n";
  return s == "hi" ? 0 : 1;
}
''')
C.append(r'''#include <ccomplex>
#include <iostream>
int main() {
  std::cout << sizeof(_Complex double) << "\n";
  return 0;
}
''')
C.append(r'''#include <ctgmath>
#include <cmath>
#include <iostream>
int main() {
  double x = std::sin(0.0) + std::cos(0.0);
  std::cout << x << "\n";
  return 0;
}
''')
C.append(r'''#include <cstdalign>
#include <iostream>
int main() {
  struct alignas(8) S { int x; };
  std::cout << alignof(S) << " " << __STDCPP_DEFAULT_NEW_ALIGNMENT__ << "\n";
  return alignof(S) == 8 ? 0 : 1;
}
''')
C.append(r'''#include <cstdbool>
#include <iostream>
int main() {
  bool b = true;
  std::cout << b << "\n";
  return b ? 0 : 1;
}
''')
C.append(r'''#include <chrono>
#include <iostream>
int main() {
  std::chrono::seconds s(5);
  std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds> tp(s);
  std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds> tp2 = tp + std::chrono::seconds(3);
  auto d = tp2 - tp;
  std::cout << d.count() << " " << (tp < tp2) << "\n";
  return (d.count() == 3 && tp < tp2) ? 0 : 1;
}
''')
C.append(r'''#include <chrono>
#include <iostream>
int main() {
  auto now = std::chrono::system_clock::now();
  auto to = std::chrono::system_clock::to_time_t(now);
  auto back = std::chrono::system_clock::from_time_t(to);
  std::cout << (back <= now) << "\n";
  return 0;
}
''')
C.append(r'''#include <chrono>
#include <iostream>
int main() {
  auto t0 = std::chrono::steady_clock::now();
  auto t1 = std::chrono::steady_clock::now();
  std::cout << (t1 >= t0) << "\n";
  return t1 >= t0 ? 0 : 1;
}
''')
C.append(r'''#include <chrono>
#include <iostream>
int main() {
  using H = std::chrono::high_resolution_clock;
  auto a = H::now();
  auto b = H::now();
  std::cout << (b >= a) << " " << H::is_steady << "\n";
  return b >= a ? 0 : 1;
}
''')
C.append(r'''#include <iterator>
#include <vector>
#include <string>
#include <iostream>
int main() {
  std::vector<std::string> src{"a", "b", "c"};
  std::vector<std::string> dst(std::make_move_iterator(src.begin()), std::make_move_iterator(src.end()));
  std::cout << dst.size() << " " << dst[0] << dst[2] << "\n";
  return (dst.size() == 3 && dst[0] == "a" && dst[2] == "c") ? 0 : 1;
}
''')
C.append(r'''#include <iterator>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2};
  auto mi = std::make_move_iterator(v.begin());
  int x = *mi;
  std::cout << x << "\n";
  return x == 1 ? 0 : 1;
}
''')
C.append(r'''#include <iterator>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  auto it = std::prev(v.end());
  auto it2 = std::prev(v.end(), 2);
  std::cout << *it << " " << *it2 << "\n";
  return (*it == 3 && *it2 == 2) ? 0 : 1;
}
''')
C.append(r'''#include <iterator>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  auto it = std::next(v.begin());
  auto it2 = std::next(v.begin(), 2);
  std::cout << *it << " " << *it2 << "\n";
  return (*it == 2 && *it2 == 3) ? 0 : 1;
}
''')
C.append(r'''#include <memory>
#include <iostream>
int main() {
  std::unique_ptr<int> p(new int(3));
  std::shared_ptr<int> s = std::move(p);
  std::cout << *s << " " << (p == nullptr) << "\n";
  return *s == 3 ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_lvalue_reference<int&>::value;
  bool b = std::is_lvalue_reference<int&&>::value;
  bool c = std::is_lvalue_reference<int>::value;
  std::cout << a << b << c << "\n";
  return (a && !b && !c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
int main() {
  bool a = std::is_rvalue_reference<int&&>::value;
  bool b = std::is_rvalue_reference<int&>::value;
  bool c = std::is_rvalue_reference<int>::value;
  std::cout << a << b << c << "\n";
  return (a && !b && !c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct S { int m; void f(); };
int main() {
  bool a = std::is_member_pointer<int S::*>::value;
  bool b = std::is_member_pointer<void (S::*)()>::value;
  bool c = std::is_member_pointer<int*>::value;
  std::cout << a << b << c << "\n";
  return (a && b && !c) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct S { int m; void f(); };
int main() {
  bool a = std::is_member_object_pointer<int S::*>::value;
  bool b = std::is_member_object_pointer<void (S::*)()>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
''')
C.append(r'''#include <type_traits>
#include <iostream>
struct S { int m; void f() {} };
int main() {
  bool a = std::is_member_function_pointer<void (S::*)()>::value;
  bool b = std::is_member_function_pointer<int S::*>::value;
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
''')
emit(B, C)
