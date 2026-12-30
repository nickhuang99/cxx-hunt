STD = "c++20"
FEATURES = [
 dict(slug="01-io-basic-stringbuf-view", feature="std::basic_stringbuf::view", paper="N4861", page="io/basic stringbuf/view",
      code=r'''#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::basic_stringbuf<char> sb{"abcde"};
  std::string_view v = sb.view();
  std::printf("size=%zu first=%c\n", v.size(), v.empty() ? '?' : v[0]); }'''),
 dict(slug="02-io-basic-stringbuf-get-allocator", feature="std::basic_stringbuf::get_allocator", paper="N4861", page="io/basic stringbuf/get allocator",
      code=r'''#include <sstream>
#include <cstdio>
int main(){ std::basic_stringbuf<char> sb{"hi"}; auto a = sb.get_allocator(); sb.str("longer");
  std::printf("s=%s same=%d\n", sb.str().c_str(), (int)(a == std::allocator<char>{})); }'''),
 dict(slug="03-io-basic-stringbuf-view-2", feature="std::basic_stringbuf::view (after str() replace)", paper="N4861", page="io/basic stringbuf/view",
      code=r'''#include <sstream>
#include <cstdio>
int main(){ std::basic_stringbuf<char> sb; sb.str("abc");
  auto n1 = sb.view().size(); sb.str("hello world"); auto n2 = sb.view().size();
  std::printf("n1=%zu n2=%zu\n", n1, n2); }'''),
 dict(slug="04-io-basic-stringbuf-str", feature="std::basic_stringbuf::str", paper="N4861", page="io/basic stringbuf/str",
      code=r'''#include <sstream>
#include <cstdio>
int main(){ std::basic_stringbuf<char> sb; std::ostream os{&sb}; os << "num=" << 7;
  auto s = sb.str(); sb.str(s + "!");
  std::printf("s1=[%s] s2=[%s]\n", s.c_str(), sb.str().c_str()); }'''),
 dict(slug="05-io-basic-istringstream-str", feature="std::basic_istringstream::str", paper="N4861", page="io/basic istringstream/str",
      code=r'''#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::istringstream is{"aa bb"}; is.str("cc"); is >> is.rdbuf();
  std::printf("s=[%s]\n", is.str().c_str()); }'''),
 dict(slug="06-io-basic-stringstream-str", feature="std::basic_stringstream::str", paper="N4861", page="io/basic stringstream/str",
      code=r'''#include <sstream>
#include <cstdio>
int main(){ std::stringstream ss; ss << "x" << 5;
  auto s = ss.str(); ss.str("");
  std::printf("s=[%s] empty=%d\n", s.c_str(), (int)ss.str().empty()); }'''),
 dict(slug="07-io-manip-unitbuf", feature="std::unitbuf", paper="N4861", page="io/manip/unitbuf",
      code=r'''#include <sstream>
#include <iostream>
#include <cstdio>
int main(){ std::ostringstream os; os << std::unitbuf << "a"; auto n1 = os.str().size();
  os << std::nounitbuf << "b";
  std::printf("n1=%zu n2=%zu\n", n1, os.str().size()); }'''),
 dict(slug="08-io-manip-endl", feature="std::endl", paper="N4861", page="io/manip/endl",
      code=r'''#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os; os << "a" << std::endl << "b";
  auto s = os.str(); std::printf("size=%zu nl=%d last=%d\n", s.size(), (int)(s[1]=='\n'), (int)(s.back()=='b')); }'''),
 dict(slug="09-io-basic-ostringstream-str", feature="std::basic_ostringstream::str", paper="N4861", page="io/basic ostringstream/str",
      code=r'''#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os{"pre"}; os << "post";
  std::printf("s=[%s] len=%zu\n", os.str().c_str(), os.str().size()); }'''),
 dict(slug="10-atomic-atomic-is-lock-free", feature="std::atomic_is_lock_free", paper="N4861", page="atomic/atomic is lock free",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{0}; std::atomic<long long> b{0};
  std::printf("int=%d lf=%d\n", (int)std::atomic_is_lock_free(&a), (int)b.is_lock_free()); }'''),
 dict(slug="11-atomic-atomic-flag-clear", feature="std::atomic_flag::clear", paper="N4861", page="atomic/atomic flag/clear",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic_flag f = ATOMIC_FLAG_INIT; f.test_and_set();
  f.clear(); bool b = f.test_and_set(); f.clear(std::memory_order_release);
  std::printf("after_set=%d\n", (int)b); }'''),
 dict(slug="12-atomic-atomic-compare-exchange", feature="std::atomic::compare_exchange_weak/strong", paper="N4861", page="atomic/atomic/compare exchange",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{10}; int exp = 10;
  bool ok = a.compare_exchange_strong(exp, 20);
  int exp2 = 5; bool bad = a.compare_exchange_weak(exp2, 30);
  std::printf("ok=%d val=%d bad=%d exp=%d\n", (int)ok, a.load(), (int)bad, exp2); }'''),
 dict(slug="13-atomic-atomic-flag-test-and-set", feature="std::atomic_flag::test_and_set", paper="N4861", page="atomic/atomic flag/test and set",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool a = f.test_and_set(); bool b = f.test_and_set(std::memory_order_acquire);
  std::printf("a=%d b=%d\n", (int)a, (int)b); }'''),
 dict(slug="14-concepts", feature="Concepts library (<concepts>)", paper="N4861", page="concepts",
      code=r'''#include <concepts>
#include <cstdio>
int main(){ std::printf("int=%d sames=%d\n", (int)std::integral<int>, (int)std::same_as<int,int>); }'''),
 dict(slug="15-concepts-2", feature="std::derived_from / std::convertible_to", paper="N4861", page="concepts",
      code=r'''#include <concepts>
#include <cstdio>
struct B {}; struct D : B {};
int main(){ std::printf("derived=%d conv=%d\n", (int)std::derived_from<D,B>, (int)std::convertible_to<int,long>); }'''),
 dict(slug="16-concepts-3", feature="std::predicate / std::invocable", paper="N4861", page="concepts",
      code=r'''#include <concepts>
#include <cstdio>
int main(){ auto f = [](int x){ return x > 0; };
  std::printf("pred=%d inv=%d\n", (int)std::predicate<decltype(f), int>, (int)std::invocable<decltype(f), int>); }'''),
 dict(slug="17-concepts-4", feature="std::equality_comparable / std::totally_ordered", paper="N4861", page="concepts",
      code=r'''#include <concepts>
#include <cstdio>
struct P { int a; bool operator==(const P&) const = default; bool operator<(const P& o) const { return a < o.a; } };
int main(){ std::printf("eq=%d ord=%d\n", (int)std::equality_comparable<P>, (int)std::totally_ordered<P>); }'''),
 dict(slug="18-chrono", feature="<chrono> calendar types (std::chrono::year_month_day)", paper="N4861", page="chrono",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month_day ymd{year{2024}, month{2}, day{29}};
  std::printf("ok=%d leap=%d\n", (int)ymd.ok(), (int)year{2024}.is_leap()); }'''),
 dict(slug="19-chrono-2", feature="std::chrono::weekday / weekday_indexed", paper="N4861", page="chrono",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  weekday wd{5}; weekday_indexed wi{wd, 2};
  std::printf("wd=%u idx=%u ok=%d\n", wd.c_encoding(), wi.index(), (int)wi.ok()); }'''),
 dict(slug="20-chrono-day-operator-arith-2", feature="std::chrono::day operator+ / operator- (with days)", paper="N4861", page="chrono/day/operator arith 2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  day d{15}; day a = d + days{2}; day b = days{3} + d; day c = a - days{1};
  std::printf("a=%u b=%u c=%u diff=%ld\n", a.operator unsigned(), b.operator unsigned(), c.operator unsigned(), (long)(a - d).count()); }'''),
]
