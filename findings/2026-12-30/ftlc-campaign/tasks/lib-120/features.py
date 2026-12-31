STD = "c++20"
FEATURES = [
 dict(slug="01-day-operator-arith2", feature="std::chrono::operator+, operator- (day)", paper="P1367R0 (C++20)", page="chrono/day/operator arith 2",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  day d = day{5} + days{3};
  day e = day{20} - days{10};
  std::printf("%u %u\n", (unsigned)d, (unsigned)e); }'''),
 dict(slug="02-day-operator-ltlt", feature="std::chrono::operator<<(day)", paper="P1367R0 (C++20)", page="chrono/day/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::day{7};
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="03-duration-values", feature="std::chrono::duration_values", paper="N3337 (C++11)", page="chrono/duration values",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using T = std::chrono::duration_values<int>;
  std::printf("%d %d %d\n", T::zero(), T::max(), T::min()); }'''),
 dict(slug="04-duration-formatter", feature="std::formatter<std::chrono::duration>", paper="P1361R2 / P2592R3", page="chrono/duration/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{}", std::chrono::seconds{90});
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="05-duration-formatter-dup", feature="std::formatter<std::chrono::duration> (dup page)", paper="P1361R2 / P2592R3", page="chrono/duration/formatter",
      note="duplicate page within batch — aspect: %H:%M:%S spec",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{:%H:%M:%S}", std::chrono::seconds{3661});
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="06-duration-from-stream", feature="std::chrono::from_stream (duration)", paper="P1367R0 (C++20)", page="chrono/duration/from stream",
      code=r'''#include <chrono>
#include <sstream>
#include <cstdio>
int main(){ std::istringstream in("01h 30min");
  std::chrono::minutes m{};
  std::chrono::from_stream(in, "%Hh %Mmin", m);
  std::printf("%lld\n", (long long)m.count());
  std::istringstream j("42");
  std::chrono::seconds sec{}; std::chrono::from_stream(j, "%S", sec);
  std::printf("%lld\n", (long long)sec.count()); }'''),
 dict(slug="07-duration-operator-arith4", feature="operator+,-,*,/,%(duration)", paper="N3337 (C++11)", page="chrono/duration/operator arith4",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto a = seconds{10} + seconds{5}; auto b = a * 2; auto c = b / 3; auto r = b % seconds{7};
  std::printf("%lld %lld %lld %lld\n", (long long)a.count(), (long long)b.count(), (long long)c.count(), (long long)r.count()); }'''),
 dict(slug="08-duration-operator-cmp", feature="operator==,!=,<,<=,>,>=,<=>(duration)", paper="P1614R2 (C++20)", page="chrono/duration/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  seconds a{10}; minutes b{1};
  std::printf("%d %d %d %d\n", (int)(a<b), (int)(a==b), (int)(a<=b), (int)((a<=>b)<0)); }'''),
 dict(slug="09-duration-operator-ltlt", feature="std::chrono::operator<<(duration)", paper="P1367R0 (C++20)", page="chrono/duration/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::ostringstream o; o << std::chrono::milliseconds{1500};
  std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="10-file-clock-formatter", feature="std::formatter<std::chrono::file_time>", paper="P1361R2 / P2592R3", page="chrono/file clock/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::file_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::string s = std::format("{:%Y-%m-%d}", t);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="11-file-clock-operator-ltlt", feature="std::chrono::operator<<(file_time)", paper="P1367R0 (C++20)", page="chrono/file clock/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::file_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::ostringstream o; o << t; std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="12-gps-clock-formatter", feature="std::formatter<std::chrono::gps_time>", paper="P1361R2 / P2592R3", page="chrono/gps clock/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::gps_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::string s = std::format("{:%Y-%m-%d %H:%M:%S}", t);
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="13-gps-clock-operator-ltlt", feature="std::chrono::operator<<(gps_time)", paper="P1367R0 (C++20)", page="chrono/gps clock/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::gps_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::ostringstream o; o << t; std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="14-hh-mm-ss-formatter", feature="std::formatter<std::chrono::hh_mm_ss>", paper="P1361R2 / P2592R3", page="chrono/hh mm ss/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::hh_mm_ss h{std::chrono::seconds{3661}};
  std::string s = std::format("{}", h);
  std::printf("%s %lld %lld\n", s.c_str(), (long long)h.hours().count(), (long long)h.minutes().count()); }'''),
 dict(slug="15-hh-mm-ss-operator-ltlt", feature="std::chrono::operator<<(hh_mm_ss)", paper="P1367R0 (C++20)", page="chrono/hh mm ss/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::hh_mm_ss h{std::chrono::seconds{3661}};
  std::ostringstream o; o << h; std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="16-high-resolution-clock", feature="std::chrono::high_resolution_clock", paper="N3337 (C++11)", page="chrono/high resolution clock",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using C = std::chrono::high_resolution_clock;
  auto a = C::now(); auto b = C::now();
  std::printf("%d %d\n", (int)(b >= a), (int)C::is_steady); }'''),
 dict(slug="17-leap-second-operator-cmp", feature="operator==,<,<=,>,>=,<=>(leap_second)", paper="P2674R1 / P1614R2 (C++20)", page="chrono/leap second/operator cmp",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  const auto& ls = get_tzdb().leap_seconds;
  if (ls.size() < 2) { std::printf("no-leap %zu\n", ls.size()); return 0; }
  leap_second a = ls[0], b = ls[0], c = ls[1];
  std::printf("%d %d %d %d\n", (int)(a == b), (int)(a != c), (int)(a < c), (int)((a <=> c) < 0)); }'''),
 dict(slug="18-local-info-formatter", feature="std::formatter<std::chrono::local_info>", paper="P2592R3 (C++23)", page="chrono/local info/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::local_info li{}; li.result = std::chrono::local_info::unique;
  std::string s = std::format("{}", li);
  std::printf("%d\n", (int)!s.empty()); }'''),
 dict(slug="19-local-info-operator-ltlt", feature="std::chrono::operator<<(local_info)", paper="P1367R0 (C++20)", page="chrono/local info/operator ltlt",
      code=r'''#include <chrono>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::chrono::local_info li{}; li.result = std::chrono::local_info::unique;
  std::ostringstream o; o << li; std::printf("%s\n", o.str().c_str()); }'''),
 dict(slug="20-local-t-formatter", feature="std::formatter<std::chrono::local_time>", paper="P1361R2 / P2592R3", page="chrono/local t/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::local_time<std::chrono::seconds> t{std::chrono::seconds{0}};
  std::string s = std::format("{:%Y-%m-%d}", t);
  std::printf("%s\n", s.c_str()); }'''),
]
