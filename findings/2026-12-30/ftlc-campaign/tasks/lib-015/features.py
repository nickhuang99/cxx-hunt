STD = "c++23"
FEATURES = [
 dict(slug="01-header-charconv", feature="<charconv> header", paper="P0067R5", page="header/charconv",
      code=r'''#include <charconv>
#include <cstdio>
int main(){
  char buf[64];
  auto r = std::to_chars(buf, buf + 64, 12345);
  int v = 0;
  auto f = std::from_chars(buf, r.ptr, v);
  const char bad[] = "12x";
  int w = 0;
  auto e = std::from_chars(bad, bad + 3, w);
  printf("%d %d %d %d %d\n", (int)(r.ptr - buf), (int)(f.ec == std::errc()), v, (int)(e.ec != std::errc()), (int)(e.ptr - bad));
}'''),
 dict(slug="02-header-ostream", feature="<ostream> header", paper="N/A", page="header/ostream",
      code=r'''#include <ostream>
#include <sstream>
#include <cstdio>
int main(){
  std::ostringstream o;
  std::ostream& os = o;
  os << 42 << ' ' << 3.5;
  os.put('!');
  os.flush();
  printf("%s %d\n", o.str().c_str(), (int)(bool)os);
}'''),
 dict(slug="03-header-map", feature="<map> header", paper="N/A", page="header/map",
      code=r'''#include <map>
#include <cstdio>
int main(){
  std::map<int, int> m{{1, 10}, {2, 20}};
  m[3] = 30;
  m.insert({2, 99});
  auto it = m.find(3);
  printf("%zu %d %d %d\n", m.size(), (int)m.contains(2), it->second, m.begin()->first);
}'''),
 dict(slug="04-header-source-location", feature="<source_location> header", paper="P1208R6", page="header/source_location",
      code=r'''#include <source_location>
#include <cstring>
#include <cstdio>
int main(){
  std::source_location loc = std::source_location::current();
  const char* f = loc.file_name();
  size_t n = std::strlen(f);
  bool ends = n >= 8 && std::strcmp(f + n - 8, "case.cpp") == 0;
  printf("%d %d %d %d\n", (int)loc.line(), (int)ends, (int)(loc.function_name()[0] != 0), (int)(loc.column() > 0));
}'''),
 dict(slug="05-types-floating-point", feature="std::floating-point types (std::float32_t / std::float64_t)", paper="P1467R9", page="types/floating-point",
      verdict_override="支持",
      note="gcc==ftlc identical (1.5 2.5 4); clang 23.1.7 cc=1 是工具链口径所致（-dM 测得 clang 不定义 __STDCPP_FLOAT32_T__/__STDCPP_FLOAT64_T__，libstdc++ 16 <stdfloat> 按宏门空开），非 ftlc 差异；同 lib-011/11",
      code=r'''#include <stdfloat>
#include <cstdio>
int main(){
  std::float32_t a = 1.5f;
  std::float64_t b = 2.5;
  printf("%.1f %.1f %d\n", (double)a, (double)b, (int)sizeof(std::float32_t));
}'''),
 dict(slug="06-types-floating-point-2", feature="std::floating-point types (std::float32_t / std::float64_t) [dup]", paper="P1467R9", page="types/floating-point",
      verdict_override="支持",
      note="dup of 05 (矩阵该页重复一行)；clang 23.1.7 cc=1 同 05 原因（不定义 __STDCPP_FLOAT32_T__），gcc==ftlc identical",
      code=r'''#include <stdfloat>
#include <cstdio>
int main(){
  std::float32_t a = 1.5f;
  std::float64_t b = 2.5;
  printf("%.1f %.1f %d\n", (double)a, (double)b, (int)sizeof(std::float32_t));
}'''),
 dict(slug="07-header-deque", feature="<deque> header", paper="N/A", page="header/deque",
      code=r'''#include <deque>
#include <cstdio>
int main(){
  std::deque<int> d;
  d.push_back(2);
  d.push_front(1);
  d.push_back(3);
  int s = 0;
  for (int x : d) s += x;
  printf("%zu %d %d %d\n", d.size(), d[0], d[2], s);
}'''),
 dict(slug="08-header", feature="Standard library headers (header)", paper="N/A", page="header",
      code=r'''#include <concepts>
#include <bit>
#include <span>
#include <string_view>
#include <optional>
#include <cstdio>
int main(){
  static_assert(std::integral<int>);
  unsigned x = 8u;
  std::optional<int> o = 5;
  std::string_view sv = "abc";
  std::span<const char> sp(sv);
  printf("%zu %d %d\n", sp.size(), (int)o.value_or(0), (int)std::countr_zero(x));
}'''),
 dict(slug="09-header-debugging", feature="<debugging> header", paper="P2546R5", page="header/debugging",
      note="<debugging> 是 C++26 内容（P2546R5），在 -std=c++23 下三方一致拒绝（同 lib-002/18）",
      code=r'''#include <debugging>
#include <cstdio>
int main(){ std::is_debugger_present(); printf("ok\n"); }'''),
 dict(slug="10-error", feature="Diagnostics library (error)", paper="N/A", page="error",
      code=r'''#include <system_error>
#include <exception>
#include <cstdio>
int main(){
  std::error_code ec = std::make_error_code(std::errc::invalid_argument);
  std::exception_ptr ep;
  try { throw 7; } catch (...) { ep = std::current_exception(); }
  int v = 0;
  try { std::rethrow_exception(ep); } catch (int x) { v = x; }
  printf("%d %d %d %d\n", (int)ec.value(), (int)(ec == std::errc::invalid_argument), v, (int)(bool)ec);
}'''),
 dict(slug="11-vector-bool-reference", feature="std::vector<bool>::reference", paper="N/A", page="container/vector_bool/reference",
      note="正例（flip/赋值/隐式转 bool）三方一致；附加观察：ftlc 的 std::vector<bool>::reference 实为 bool&（probe: std::is_same_v<R,bool&> ftlc=1 gcc/clang=0），= known #274，不另提",
      code=r'''#include <vector>
#include <cstdio>
int main(){
  std::vector<bool> v{false, true, false};
  std::vector<bool>::reference r = v[0];
  r = true;
  v[1].flip();
  bool flip0 = r;
  r.flip();
  printf("%zu %d %d %d %d\n", v.size(), (int)v[0], (int)v[1], (int)v[2], (int)flip0);
}'''),
 dict(slug="12-allocator-traits-allocate-at-least", feature="std::allocator_traits::allocate_at_least", paper="P0401R6", page="memory/allocator_traits/allocate_at_least",
      note="含 allocate_at_least 结果回传 allocator_traits::deallocate 的正常路径",
      code=r'''#include <memory>
#include <cstdio>
int main(){
  std::allocator<int> a;
  auto r = std::allocator_traits<std::allocator<int>>::allocate_at_least(a, 5);
  printf("%d %d\n", (int)(r.ptr != nullptr), (int)(r.count >= 5));
  std::allocator_traits<std::allocator<int>>::deallocate(a, r.ptr, r.count);
}'''),
 dict(slug="13-allocator-traits-allocate-at-least-2", feature="std::allocator_traits::allocate_at_least [dup]", paper="P0401R6", page="memory/allocator_traits/allocate_at_least",
      note="dup of 12 (矩阵该页重复一行)",
      code=r'''#include <memory>
#include <cstdio>
int main(){
  std::allocator<int> a;
  auto r = std::allocator_traits<std::allocator<int>>::allocate_at_least(a, 5);
  printf("%d %d\n", (int)(r.ptr != nullptr), (int)(r.count >= 5));
  std::allocator_traits<std::allocator<int>>::deallocate(a, r.ptr, r.count);
}'''),
 dict(slug="14-default-delete", feature="std::default_delete", paper="N/A", page="memory/default_delete",
      code=r'''#include <memory>
#include <type_traits>
#include <cstdio>
int main(){
  std::default_delete<int> d;
  int* p = new int(7);
  d(p);
  std::default_delete<int[]> da;
  int* arr = new int[2]{3, 4};
  da(arr);
  std::unique_ptr<int, std::default_delete<int>> u(new int(5));
  printf("%d %d\n", *u, (int)std::is_empty_v<std::default_delete<int>>);
}'''),
 dict(slug="15-out-ptr-t", feature="std::out_ptr_t::out_ptr_t (constructor)", paper="P1132R8", page="memory/out_ptr_t/out_ptr_t",
      code=r'''#include <memory>
#include <cstdio>
int main(){
  std::unique_ptr<int> u(new int(1));
  std::out_ptr_t<std::unique_ptr<int>&, int*> op(u);
  printf("%d %d\n", (int)(op.operator int**() != nullptr), (int)(u == nullptr));
}'''),
 dict(slug="16-out-ptr-t-dtor", feature="std::out_ptr_t::~out_ptr_t (destructor)", paper="P1132R8", page="memory/out_ptr_t/~out_ptr_t",
      code=r'''#include <memory>
#include <cstdio>
int main(){
  std::unique_ptr<int> u(new int(1));
  {
    std::out_ptr_t<std::unique_ptr<int>&, int*> op(u);
    *op.operator int**() = new int(2);
  }
  printf("%d\n", *u);
}'''),
 dict(slug="17-out-ptr-t-operator-ptr", feature="std::out_ptr_t::operator Pointer* / operator void**", paper="P1132R8", page="memory/out_ptr_t/operator_ptr",
      code=r'''#include <memory>
#include <cstdio>
int main(){
  std::unique_ptr<int> u;
  std::out_ptr_t<std::unique_ptr<int>&, int*> op(u);
  int** pp = static_cast<int**>(op);
  void** vp = static_cast<void**>(op);
  printf("%d %d\n", (int)(pp != nullptr), (int)(vp != nullptr));
}'''),
 dict(slug="18-memory", feature="Memory management library (memory)", paper="N/A", page="memory",
      code=r'''#include <memory>
#include <cstdio>
int main(){
  alignas(int) unsigned char buf[sizeof(int)];
  int* p = std::construct_at(reinterpret_cast<int*>(buf), 5);
  int v = *p;
  std::destroy_at(p);
  std::allocator<int> a;
  int* q = a.allocate(2);
  bool nn = q != nullptr;
  a.deallocate(q, 2);
  printf("%d %d %d\n", v, (int)nn, (int)(std::pointer_traits<int*>::pointer_to(v) == &v));
}'''),
 dict(slug="19-allocator-traits", feature="std::allocator_traits", paper="N/A (C++11)", page="memory/allocator_traits",
      code=r'''#include <memory>
#include <type_traits>
#include <cstdio>
int main(){
  using T = std::allocator_traits<std::allocator<int>>;
  static_assert(std::is_same_v<T::value_type, int>);
  static_assert(std::is_same_v<T::pointer, int*>);
  static_assert(std::is_same_v<T::size_type, std::size_t>);
  std::allocator<int> a;
  int* p = T::allocate(a, 3);
  printf("%d %d %d\n", (int)(p != nullptr), (int)(T::max_size(a) >= 3), (int)T::is_always_equal::value);
  T::deallocate(a, p, 3);
}'''),
 dict(slug="20-allocator-allocate-at-least", feature="std::allocator<T>::allocate_at_least", paper="P0401R6", page="memory/allocator/allocate_at_least",
      code=r'''#include <memory>
#include <cstdio>
int main(){
  std::allocator<int> a;
  std::allocation_result<int*> r = a.allocate_at_least(7);
  printf("%d %d\n", (int)(r.ptr != nullptr), (int)(r.count >= 7));
  a.deallocate(r.ptr, r.count);
}'''),
]
