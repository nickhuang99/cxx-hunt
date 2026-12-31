STD = "c++20"
FEATURES = [
 dict(slug="01-year-month-formatter", feature="std::formatter<std::chrono::year_month>", paper="P1361R2 / P2592R3", page="chrono/year month/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ using namespace std::chrono;
  year_month ym{2024y, March};
  std::string s = std::format("{}", ym);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="02-year-month-operator-arith2", feature="year_month + months / years", paper="P1367R0 (C++20)", page="chrono/year month/operator arith 2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/March + months{2}; auto b = a - years{1};
  std::printf("%d %u %d %u\n", (int)a.year(), (unsigned)a.month(), (int)b.year(), (unsigned)b.month()); }'''),
 dict(slug="03-year-month-operator-cmp", feature="operator==,<=>(year_month)", paper="P1614R2 (C++20)", page="chrono/year month/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = 2024y/March, b = 2024y/April;
  std::printf("%d %d %d\n", (int)(a<b), (int)(a==a), (int)((a<=>b)<0)); }'''),
 dict(slug="04-year-month-operator-ltlt", feature="std::chrono::operator<<(year_month)", paper="P1367R0 (C++20)", page="chrono/year month/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::ostringstream o; o << (2024y/March);
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="05-year-formatter", feature="std::formatter<std::chrono::year>", paper="P1361R2 / P2592R3", page="chrono/year/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{}", std::chrono::year{2024});
  std::string t = std::format("{:%Y}", std::chrono::year{2024});
  std::printf("%s %s\n", s.c_str(), t.c_str()); }'''),
 dict(slug="06-year-operator-arith2", feature="std::chrono::operator+, std::chrono::operator- (year)", paper="P1367R0 (C++20)", page="chrono/year/operator arith 2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::chrono::year y = 2024y + years{2};
  std::printf("%d\n", (int)y); }'''),
 dict(slug="07-year-operator-cmp", feature="operator==,<=>(year)", paper="P1614R2 (C++20)", page="chrono/year/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::printf("%d %d %d\n", (int)(2023y < 2024y), (int)(2024y == 2024y), (int)((2025y <=> 2024y) > 0)); }'''),
 dict(slug="08-year-operator-ltlt", feature="std::chrono::operator<<(year)", paper="P1367R0 (C++20)", page="chrono/year/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::year{2024};
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="09-zoned-time-formatter", feature="std::formatter<std::chrono::zoned_time>", paper="P1361R2 / P2592R3", page="chrono/zoned time/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ using namespace std::chrono;
  zoned_time<seconds> z{"UTC", sys_seconds{seconds{0}}};
  std::string s = std::format("{:%Y-%m-%d %H:%M:%S}", z);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="10-zoned-time-operator-cmp", feature="operator==(zoned_time)", paper="P1614R2 (C++20)", page="chrono/zoned time/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  zoned_time<seconds> a{"UTC", sys_seconds{seconds{0}}}, b{"UTC", sys_seconds{seconds{1}}};
  std::printf("%d %d\n", (int)(a==a), (int)(a==b)); }'''),
 dict(slug="11-zoned-time-operator-ltlt", feature="std::chrono::operator<<(zoned_time)", paper="P1367R0 (C++20)", page="chrono/zoned time/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ using namespace std::chrono;
  zoned_time<seconds> z{"UTC", sys_seconds{seconds{0}}};
  std::ostringstream o; o << z; std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="12-concepts-library", feature="Concepts library page", paper="P0898R3 (C++20)", page="concepts",
      code=r'''#include <concepts>
#include <cstdio>
template<std::integral T> T twice(T x){ return x + x; }
int main(){ std::printf("%d\n", twice(21)); }'''),
 dict(slug="13-concepts-library-dup", feature="Concepts library page: same_as / derived_from", paper="P0898R3 (C++20)", page="concepts",
      note="duplicate page within batch — aspect: same_as / derived_from",
      code=r'''#include <concepts>
#include <cstdio>
struct A{}; struct B : A {};
int main(){ std::printf("%d %d\n", (int)std::same_as<int,int>, (int)std::derived_from<B,A>); }'''),
 dict(slug="14-concepts-library-dup2", feature="Concepts library page: convertible_to / common_with", paper="P0898R3 (C++20)", page="concepts",
      note="duplicate page within batch — aspect: convertible_to",
      code=r'''#include <concepts>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)std::convertible_to<int,long>, (int)std::convertible_to<int,int*>); }'''),
 dict(slug="15-concepts-library-dup3", feature="Concepts library page: totally_ordered / invocable", paper="P0898R3 (C++20)", page="concepts",
      note="duplicate page within batch — aspect: invocable / regular_invocable",
      code=r'''#include <concepts>
#include <cstdio>
int f(int x){ return x; }
int main(){ std::printf("%d %d\n", (int)std::invocable<decltype(&f), int>, (int)std::regular_invocable<decltype(&f), int>); }'''),
 dict(slug="16-concepts-library-dup4", feature="Concepts library page: constructible_from / assignable_from", paper="P0898R3 (C++20)", page="concepts",
      note="duplicate page within batch — aspect: constructible_from",
      code=r'''#include <concepts>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)std::constructible_from<int, int>, (int)std::default_initializable<int>); }'''),
 dict(slug="17-boolean-testable", feature="boolean-testable", paper="P0898R3 (C++20)", page="concepts/boolean-testable",
      verdict_override="支持",
      note="boolean_testable is exposition-only (not in std) — case exercises convertible_to<bool> as the user-facing equivalent; 3-way identical",
      code=r'''#include <concepts>
#include <cstdio>
template<class T> requires std::convertible_to<T, bool> int f(T v){ return (bool)v; }
int main(){ std::printf("%d %d\n", f(true), (int)std::convertible_to<bool, bool>); }'''),
 dict(slug="18-equivalence-relation", feature="std::equivalence_relation", paper="P0898R3 (C++20)", page="concepts/equivalence relation",
      code=r'''#include <concepts>
#include <cstdio>
auto eq = [](int a, int b){ return a == b; };
int main(){ std::printf("%d\n", (int)std::equivalence_relation<decltype(eq), int, int>); }'''),
 dict(slug="19-predicate", feature="std::predicate", paper="P0898R3 (C++20)", page="concepts/predicate",
      code=r'''#include <concepts>
#include <cstdio>
struct P { bool operator()(int x) const { return x > 0; } };
int main(){ std::printf("%d\n", (int)std::predicate<P, int>); }'''),
 dict(slug="20-relation", feature="std::relation", paper="P0898R3 (C++20)", page="concepts/relation",
      code=r'''#include <concepts>
#include <cstdio>
auto lt = [](int a, int b){ return a < b; };
int main(){ std::printf("%d\n", (int)std::relation<decltype(lt), int, int>); }'''),
]
