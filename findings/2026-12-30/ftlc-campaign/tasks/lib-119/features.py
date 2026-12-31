STD = "c++20"
FEATURES = [
 dict(slug="01-algorithm", feature="Algorithms library page", paper="N3337 (C++11)", page="algorithm",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3,1,2}; std::sort(v.begin(), v.end());
  std::printf("%d %d %d\n", v[0], v[1], *std::max_element(v.begin(), v.end())); }'''),
 dict(slug="02-lexicographical-compare", feature="std::lexicographical_compare", paper="N3337 (C++11)", page="algorithm/lexicographical compare",
      code=r'''#include <algorithm>
#include <string>
#include <cstdio>
int main(){ std::string a = "abc", b = "abd";
  std::printf("%d %d %d\n", (int)std::lexicographical_compare(a.begin(),a.end(),b.begin(),b.end()),
                            (int)std::lexicographical_compare(b.begin(),b.end(),a.begin(),a.end()),
                            (int)std::lexicographical_compare(a.begin(),a.end(),a.begin(),a.end())); }'''),
 dict(slug="03-random-shuffle", feature="std::shuffle", paper="N3337 (C++11)", page="algorithm/random shuffle",
      code=r'''#include <algorithm>
#include <random>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; std::mt19937 g(42);
  std::shuffle(v.begin(), v.end(), g);
  int s = 0; for (int x : v) s = s*10 + x;
  std::printf("%d %d\n", s, (int)(v.size()==5)); }'''),
 dict(slug="04-in-found-result", feature="std::ranges::in_found_result", paper="P0896R4 (C++20)", page="algorithm/ranges/return types/in found result",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto r = std::ranges::next_permutation(v);
  std::printf("%d %d\n", (int)r.found, (int)(r.in == v.end() - 0 || r.in != v.begin())); }'''),
 dict(slug="05-in-fun-result", feature="std::ranges::in_fun_result", paper="P0896R4 (C++20)", page="algorithm/ranges/return types/in fun result",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto r = std::ranges::for_each(v, [](int& x){ x *= 2; });
  std::printf("%d %d %d\n", v[0], v[2], (int)(r.in == v.end())); }'''),
 dict(slug="06-in-in-out-result", feature="std::ranges::in_in_out_result", paper="P0896R4 (C++20)", page="algorithm/ranges/return types/in in out result",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{4,5,6}, o(3);
  auto r = std::ranges::transform(a, b, o.begin(), [](int x,int y){ return x*y; });
  std::printf("%d %d %d\n", o[0], o[2], (int)(r.out == o.end())); }'''),
 dict(slug="07-in-result", feature="std::ranges::in_result", paper="P0896R4 (C++20)", page="algorithm/ranges/return types/in result",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{5,1,4};
  auto r = std::ranges::copy(v, v.begin());
  std::printf("%d %d\n", *r.in, *r.out); }'''),
 dict(slug="08-in-out-out-result", feature="std::ranges::in_out_out_result", paper="P0896R4 (C++20)", page="algorithm/ranges/return types/in out out result",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}, even, odd;
  auto r = std::ranges::partition_copy(v, std::back_inserter(even), std::back_inserter(odd), [](int x){ return x%2==0; });
  std::printf("%zu %zu %d\n", even.size(), odd.size(), (int)(r.in == v.end())); }'''),
 dict(slug="09-in-out-result", feature="std::ranges::in_out_result", paper="P0896R4 (C++20)", page="algorithm/ranges/return types/in out result",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, o(3);
  auto r = std::ranges::copy(a, o.begin());
  std::printf("%d %d\n", *(r.in - 1), *(r.out - 1)); }'''),
 dict(slug="10-min-max-result", feature="std::ranges::min_max_result", paper="P0896R4 (C++20)", page="algorithm/ranges/return types/min max result",
      code=r'''#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{4,1,9};
  auto r = std::ranges::minmax_element(v);
  std::printf("%d %d\n", *r.min, *r.max); }'''),
 dict(slug="11-algorithm-swap", feature="std::swap (algorithm page)", paper="N3337 (C++11)", page="algorithm/swap",
      code=r'''#include <algorithm>
#include <utility>
#include <cstdio>
int main(){ int a=1,b=2; std::swap(a,b);
  int arr[2]{3,4}; std::swap(arr[0], arr[1]);
  std::printf("%d %d %d %d\n", a, b, arr[0], arr[1]); }'''),
 dict(slug="12-atomic-flag-clear", feature="std::atomic_flag_clear, std::atomic_flag_clear_explicit", paper="N3337 (C++11)", page="atomic/atomic flag clear",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic_flag f = ATOMIC_FLAG_INIT;
  f.test_and_set();
  std::atomic_flag_clear_explicit(&f, std::memory_order_relaxed);
  std::printf("%d\n", (int)f.test_and_set()); }'''),
 dict(slug="13-atomic-flag-test-and-set", feature="std::atomic_flag::test_and_set", paper="N3337 (C++11)", page="atomic/atomic flag/test and set",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic_flag f = ATOMIC_FLAG_INIT;
  bool a = f.test_and_set(); bool b = f.test_and_set(std::memory_order_acquire);
  std::printf("%d %d\n", (int)a, (int)b); }'''),
 dict(slug="14-atomic-is-lock-free", feature="std::atomic_is_lock_free / ATOMIC_xxx_LOCK_FREE", paper="N3337 (C++11)", page="atomic/atomic is lock free",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{1};
  std::printf("%d %d %d\n", (int)std::atomic_is_lock_free(&a), (int)std::atomic<int>::is_always_lock_free, (int)ATOMIC_INT_LOCK_FREE); }'''),
 dict(slug="15-atomic-compare-exchange", feature="std::atomic<T>::compare_exchange_weak / strong", paper="N3337 (C++11)", page="atomic/atomic/compare exchange",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5}; int e = 5, e2 = 1;
  bool ok1 = a.compare_exchange_strong(e, 10);
  bool ok2 = a.compare_exchange_weak(e2, 20);
  std::printf("%d %d %d %d\n", (int)ok1, a.load(), (int)ok2, e2); }'''),
 dict(slug="16-chrono-library", feature="Date and time utilities (chrono library page)", paper="P0092R1/P0355R7 (C++20)", page="chrono",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  auto d = 2024y/March/15d; auto tp = sys_days{d} + 12h + 30min;
  std::printf("%d %u %u %lld\n", (int)d.year(), (unsigned)d.month(), (unsigned)d.day(),
     (long long)duration_cast<minutes>(tp.time_since_epoch()).count()); }'''),
 dict(slug="17-chrono-library-dup", feature="Date and time utilities (chrono page): durations", paper="P0092R1 (C++20)", page="chrono",
      note="duplicate page within batch — aspect: duration arithmetic + duration_cast",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  milliseconds ms = 1500ms; auto s = duration_cast<seconds>(ms);
  std::printf("%lld %lld\n", (long long)ms.count(), (long long)s.count()); }'''),
 dict(slug="18-chrono-library-dup2", feature="Date and time utilities (chrono page): calendars", paper="P0355R7 (C++20)", page="chrono",
      note="duplicate page within batch — aspect: weekday / month_day / year_month_day",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  sys_days sd{year_month_day{2023y/December/31d}}; auto wd = weekday{sd};
  std::printf("%u %u\n", (unsigned)wd.c_encoding(), (unsigned)(unsigned)wd.iso_encoding()); }'''),
 dict(slug="19-chrono-library-dup3", feature="Date and time utilities (chrono page): clocks", paper="P0355R7 (C++20)", page="chrono",
      note="duplicate page within batch — aspect: clock::is_steady + time_point relation",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::printf("%d %d %d\n", (int)steady_clock::is_steady, (int)system_clock::is_steady,
     (int)(steady_clock::now().time_since_epoch().count() >= 0)); }'''),
 dict(slug="20-day-formatter", feature="std::formatter<std::chrono::day>", paper="P2592R3 (C++23) / P1361R2", page="chrono/day/formatter",
      code=r'''#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::string s = std::format("{}", std::chrono::day{5});
  std::string t = std::format("{:%d}", std::chrono::day{5});
  std::printf("%s %s\n", s.c_str(), t.c_str()); }'''),
]
