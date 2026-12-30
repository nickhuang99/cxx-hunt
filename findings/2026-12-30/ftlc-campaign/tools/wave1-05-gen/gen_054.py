from common import emit
B = "lib-054"
C = []
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(2);
  a.store(4, std::memory_order_release);
  int v = a.load(std::memory_order_acquire);
  std::cout << v << "\n";
  return v == 4 ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(1);
  int old = a.exchange(9);
  std::cout << old << " " << a.load() << "\n";
  return (old == 1 && a.load() == 9) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(5);
  int exp = 5;
  bool ok = a.compare_exchange_strong(exp, 6);
  int exp2 = 5;
  bool bad = a.compare_exchange_strong(exp2, 7);
  std::cout << ok << " " << bad << " " << exp2 << " " << a.load() << "\n";
  return (ok && !bad && exp2 == 6) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(10);
  int r = a.fetch_add(5);
  std::cout << r << " " << a.load() << "\n";
  return (r == 10 && a.load() == 15) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(10);
  int r = a.fetch_sub(3);
  std::cout << r << " " << a.load() << "\n";
  return (r == 10 && a.load() == 7) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(0x0F);
  int r = a.fetch_and(0x3C);
  std::cout << r << " " << a.load() << "\n";
  return (r == 0x0F && a.load() == 0x0C) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(0x0C);
  int r = a.fetch_or(0x03);
  std::cout << r << " " << a.load() << "\n";
  return (r == 0x0C && a.load() == 0x0F) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(0x0F);
  int r = a.fetch_xor(0x03);
  std::cout << r << " " << a.load() << "\n";
  return (r == 0x0F && a.load() == 0x0C) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> a(1);
  bool lf = std::atomic_is_lock_free(&a);
  std::cout << lf << "\n";
  return 0;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool first = f.test_and_set();
  bool second = f.test_and_set(std::memory_order_acquire);
  std::cout << first << second << "\n";
  return (!first && second) ? 0 : 1;
}
''')
C.append(r'''#include <atomic>
#include <iostream>
int main() {
  std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  f.clear(std::memory_order_release);
  bool s = f.test_and_set(std::memory_order_relaxed);
  std::cout << s << "\n";
  return !s ? 0 : 1;
}
''')
C.append(r'''#include <regex>
#include <string>
#include <iostream>
int main() {
  std::regex re("[0-9]+");
  std::smatch m;
  std::string s = "abc123def";
  bool found = std::regex_search(s, m, re);
  std::cout << found << " " << m.str() << "\n";
  return (found && m.str() == "123") ? 0 : 1;
}
''')
C.append(r'''#include <utility>
#include <iostream>
struct S { int v; };
int main() {
  S s{7};
  S c = std::decay_copy(s);
  int n = std::decay_copy(3);
  std::cout << c.v << n << "\n";
  return (c.v == 7 && n == 3) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{2, 4, 6};
  bool a = std::all_of(v.begin(), v.end(), [](int x){ return x % 2 == 0; });
  bool n = std::none_of(v.begin(), v.end(), [](int x){ return x < 0; });
  bool y = std::any_of(v.begin(), v.end(), [](int x){ return x > 5; });
  std::cout << a << n << y << "\n";
  return (a && n && y) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{3, 1, 2};
  auto it = std::find(v.begin(), v.end(), 2);
  bool nf = std::find(v.begin(), v.end(), 9) == v.end();
  std::cout << (it - v.begin()) << " " << nf << "\n";
  return ((it - v.begin()) == 2 && nf) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{1, 2, 3}, b(5, 0);
  auto it = std::copy(a.begin(), a.end(), b.begin() + 1);
  std::cout << (it - b.begin()) << " " << b[1] << b[3] << b[4] << "\n";
  return ((it - b.begin()) == 4 && b[3] == 3 && b[4] == 0) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{4, 5, 6}, b(5, -1);
  auto it = std::copy_n(a.begin(), 2, b.begin() + 2);
  std::cout << (it - b.begin()) << " " << b[2] << b[3] << b[4] << "\n";
  return ((it - b.begin()) == 4 && b[3] == 5 && b[4] == -1) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <string>
#include <iostream>
int main() {
  std::vector<std::string> src{"a", "b"};
  std::vector<std::string> dst(2, "x");
  std::copy(std::make_move_iterator(src.begin()), std::make_move_iterator(src.end()), dst.begin());
  std::cout << dst[0] << dst[1] << "\n";
  return (dst[0] == "a" && dst[1] == "b") ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{-1, 1, 2, 3};
  std::move_backward(v.begin(), v.begin() + 3, v.end());
  std::cout << v[0] << v[1] << v[2] << v[3] << "\n";
  return (v[0] == -1 && v[1] == 1 && v[2] == 2 && v[3] == 3) ? 0 : 1;
}
''')
C.append(r'''#include <algorithm>
#include <random>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  std::mt19937 g(42);
  std::random_shuffle(v.begin(), v.end(), g);
  std::vector<int> s = v;
  std::sort(s.begin(), s.end());
  std::cout << (s == std::vector<int>({1, 2, 3, 4, 5})) << "\n";
  return (s == std::vector<int>({1, 2, 3, 4, 5})) ? 0 : 1;
}
''')
emit(B, C)
