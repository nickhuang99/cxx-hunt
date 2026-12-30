// N3642 — User-defined literals for <chrono> and <string> (C++14): "..."s and
// 1s/1ms/1us/1ns/1min/1h (integer + floating literal forms) in inline namespaces
// std::string_literals / std::chrono_literals.
#include <chrono>
#include <string>
#include <type_traits>
#include <cstdio>

using namespace std::string_literals;
using namespace std::chrono_literals;

int main() {
  std::string s1 = "hello"s;
  std::string s2 = "ab\0cd"s;  // must honour the embedded NUL: size 5
  std::string s3 = ""s;
  std::string s4 = "raw\to\"quote"s;

  auto t_h = 2h;
  auto t_min = 90min;
  auto t_s = 3s;
  auto t_ms = 250ms;
  auto t_us = 7us;
  auto t_ns = 9ns;
  auto t_frac = 1.5s;   // floating literal -> duration<unspecified> (= long double here)
  auto t_fms = 2.5ms;
  auto t_fh = 0.5h;

  static_assert(std::is_same<decltype(2h), std::chrono::hours>::value, "2h is hours");
  static_assert(std::is_same<decltype(90min), std::chrono::minutes>::value, "90min is minutes");
  static_assert(std::is_same<decltype(3s), std::chrono::seconds>::value, "3s is seconds");
  static_assert(std::is_same<decltype(250ms), std::chrono::milliseconds>::value, "250ms is milliseconds");
  static_assert(std::is_same<decltype(7us), std::chrono::microseconds>::value, "7us is microseconds");
  static_assert(std::is_same<decltype(9ns), std::chrono::nanoseconds>::value, "9ns is nanoseconds");
  static_assert(2h == std::chrono::hours(2), "value of 2h");
  static_assert(250ms == std::chrono::milliseconds(250), "value of 250ms");

  // explicit namespace spelling also works
  std::string s5 = std::literals::string_literals::operator""s("xy", 2);
  auto t_h2 = std::literals::chrono_literals::operator""h(4ULL);

  // `using namespace std::chrono;` also brings the chrono literals in (using-directive in std::chrono)
  {
    using namespace std::chrono;
    auto q = 5s;
    (void)q;
  }

  bool values_ok = t_frac.count() == 1.5L && t_fms.count() == 2.5L && t_fh.count() == 0.5L &&
                   t_h == std::chrono::hours(2) && t_min == std::chrono::minutes(90) &&
                   t_s == std::chrono::seconds(3) && t_ms == std::chrono::milliseconds(250) &&
                   t_us == std::chrono::microseconds(7) && t_ns == std::chrono::nanoseconds(9) &&
                   t_h2 == std::chrono::hours(4);

  std::printf("s1=%s s2len=%zu nul_at2=%d s3len=%zu s4len=%zu s5=%s values_ok=%d\n", s1.c_str(), s2.size(),
              (int)(s2[2] == '\0'), s3.size(), s4.size(), s5.c_str(), (int)values_ok);
  std::printf("h=%lld min=%lld s=%lld ms=%lld us=%lld ns=%lld frac=%.2f fms=%.2f fh=%.2f h2=%lld\n",
              (long long)t_h.count(), (long long)t_min.count(), (long long)t_s.count(), (long long)t_ms.count(),
              (long long)t_us.count(), (long long)t_ns.count(), (double)t_frac.count(), (double)t_fms.count(),
              (double)t_fh.count(), (long long)t_h2.count());
  return 0;
}
