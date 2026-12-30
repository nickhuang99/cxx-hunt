STD = "c++26"
FEATURES = [
 dict(slug="01-atomic-ref-fetch-min", feature="std::atomic_ref<T>::fetch_min", paper="P0493R5", page="atomic/atomic_ref/fetch_min",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ int x = 7;
  std::atomic_ref<int> r(x);
  int old = r.fetch_min(3);
  printf("%d %d\n", old, x); }'''),
 dict(slug="02-atomic-ref-address", feature="std::atomic_ref<T>::address", paper="P1960R0", page="atomic/atomic_ref/address",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ long x = 1;
  std::atomic_ref<long> r(x);
  auto p = r.address();
  *p = 5;
  printf("%ld %d\n", x, (int)(p == &x)); }'''),
 dict(slug="03-atomic-ref-fetch-max", feature="std::atomic_ref<T>::fetch_max", paper="P0493R5", page="atomic/atomic_ref/fetch_max",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ int x = 4;
  std::atomic_ref<int> r(x);
  int old = r.fetch_max(10, std::memory_order_relaxed);
  printf("%d %d\n", old, x); }'''),
 dict(slug="04-atomic-ref-fetch-min-const", feature="std::atomic_ref<T>::fetch_min (second overload)", paper="P0493R5", page="atomic/atomic_ref/fetch_min",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ unsigned x = 40;
  std::atomic_ref<unsigned> r(x);
  unsigned old = r.fetch_min(15u, std::memory_order_acq_rel);
  printf("%u %u\n", old, x); }'''),
 dict(slug="05-atomic-fetch-max", feature="std::atomic<T>::fetch_max", paper="P0493R5", page="atomic/atomic/fetch_max",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5};
  int old = a.fetch_max(12);
  printf("%d %d\n", old, a.load()); }'''),
 dict(slug="06-atomic-fetch-min", feature="std::atomic<T>::fetch_min", paper="P0493R5", page="atomic/atomic/fetch_min",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5};
  int old = a.fetch_min(2);
  printf("%d %d\n", old, a.load()); }'''),
 dict(slug="07-atomic-fetch-max-explicit", feature="std::atomic<T>::fetch_max (explicit order)", paper="P0493R5", page="atomic/atomic/fetch_max",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<unsigned> a{7u};
  unsigned old = a.fetch_max(9u, std::memory_order_seq_cst);
  printf("%u %u\n", old, a.load()); }'''),
 dict(slug="08-atomic-fetch-min-explicit", feature="std::atomic<T>::fetch_min (explicit order)", paper="P0493R5", page="atomic/atomic/fetch_min",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<unsigned> a{7u};
  unsigned old = a.fetch_min(3u, std::memory_order_acq_rel);
  printf("%u %u\n", old, a.load()); }'''),
 dict(slug="09-atomic-fetch-xor", feature="std::atomic_fetch_xor / _explicit", paper="C++11 [atomics.types.operations]", page="atomic/atomic_fetch_xor",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<unsigned> a{0b1010u};
  unsigned r1 = std::atomic_fetch_xor(&a, 0b1111u);
  unsigned r2 = std::atomic_fetch_xor_explicit(&a, 1u, std::memory_order_relaxed);
  printf("%u %u %u\n", r1, r2, a.load()); }'''),
 dict(slug="10-atomic-ref-notify-all", feature="std::atomic_ref<T>::notify_all", paper="P1960R0", page="atomic/atomic_ref/notify_all",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ int x = 0;
  std::atomic_ref<int> r(x);
  r.store(1);
  r.notify_all();
  r.wait(0);
  printf("%d\n", x); }'''),
 dict(slug="11-year-month-day-last-hash", feature="std::hash<std::chrono::year_month_day_last>", paper="P2592R3", page="chrono/year_month_day_last/hash",
      code=r'''#include <chrono>
#include <cstdio>
#include <unordered_set>
int main(){ std::chrono::year_month_day_last d{std::chrono::year{2024}, std::chrono::month_day_last{std::chrono::month{2}}};
  std::hash<std::chrono::year_month_day_last> h;
  auto a = h(d), b = h(d);
  std::unordered_set<std::chrono::year_month_day_last, std::hash<std::chrono::year_month_day_last>> s;
  s.insert(d); s.insert(d);
  printf("%d %zu\n", (int)(a == b), s.size()); }'''),
 dict(slug="12-year-month-day-last-hash-enabled", feature="std::hash<std::chrono::year_month_day_last> (enabled)", paper="P2592R3", page="chrono/year_month_day_last/hash",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using T = std::chrono::year_month_day_last;
  printf("enabled=%d\n", (int)std::is_default_constructible_v<std::hash<T>>);
  std::unordered_multiset<T, std::hash<T>> s; s.insert(T{std::chrono::year{2023}, std::chrono::month_day_last{std::chrono::month{1}}});
  printf("n=%zu\n", s.size()); }'''),
 dict(slug="13-year-month-day-hash", feature="std::hash<std::chrono::year_month_day>", paper="P2592R3", page="chrono/year_month_day/hash",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ std::chrono::year_month_day d{std::chrono::year{2024}, std::chrono::month{3}, std::chrono::day{15}};
  std::hash<std::chrono::year_month_day> h;
  printf("%d\n", (int)(h(d) == h(d))); }'''),
 dict(slug="14-year-month-day-hash-distinct", feature="std::hash<std::chrono::year_month_day> (unequal dates)", paper="P2592R3", page="chrono/year_month_day/hash",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::hash<year_month_day> h;
  auto a = h(year_month_day{year{2024}, month{3}, day{15}});
  auto b = h(year_month_day{year{2024}, month{3}, day{16}});
  printf("%d\n", (int)(a != b)); }'''),
 dict(slug="15-month-weekday-last-hash", feature="std::hash<std::chrono::month_weekday_last>", paper="P2592R3", page="chrono/month_weekday_last/hash",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  month_weekday_last m{month{5}, weekday_last{weekday{2}}};
  std::hash<month_weekday_last> h;
  printf("%d\n", (int)(h(m) == h(m))); }'''),
 dict(slug="16-month-weekday-last-hash-set", feature="std::hash<std::chrono::month_weekday_last> (in set)", paper="P2592R3", page="chrono/month_weekday_last/hash",
      code=r'''#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::unordered_set<month_weekday_last, std::hash<month_weekday_last>> s;
  s.insert(month_weekday_last{month{5}, weekday_last{weekday{2}}});
  s.insert(month_weekday_last{month{5}, weekday_last{weekday{2}}});
  printf("n=%zu\n", s.size()); }'''),
 dict(slug="17-leap-second-hash", feature="std::hash<std::chrono::leap_second>", paper="P2592R3", page="chrono/leap_second/hash",
      code=r'''#include <chrono>
#include <cstdio>
#include <vector>
int main(){ using namespace std::chrono;
  std::hash<leap_second> h;
  const auto &t = leap_seconds();
  auto a = h(t[0]);
  printf("%d %zu\n", (int)(a == h(t[0])), t.size() > 0 ? 1u : 0u); }'''),
 dict(slug="18-leap-second-hash-set", feature="std::hash<std::chrono::leap_second> (in set)", paper="P2592R3", page="chrono/leap_second/hash",
      code=r'''#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::unordered_set<leap_second, std::hash<leap_second>> s;
  for (const auto &ls : leap_seconds()) s.insert(ls);
  printf("n=%zu\n", s.size()); }'''),
 dict(slug="19-month-day-last-hash", feature="std::hash<std::chrono::month_day_last>", paper="P2592R3", page="chrono/month_day_last/hash",
      code=r'''#include <chrono>
#include <cstdio>
int main(){ using namespace std::chrono;
  month_day_last m{month{2}};
  std::hash<month_day_last> h;
  printf("%d\n", (int)(h(m) == h(m))); }'''),
 dict(slug="20-month-day-last-hash-set", feature="std::hash<std::chrono::month_day_last> (in set)", paper="P2592R3", page="chrono/month_day_last/hash",
      code=r'''#include <chrono>
#include <unordered_set>
#include <cstdio>
int main(){ using namespace std::chrono;
  std::unordered_set<month_day_last, std::hash<month_day_last>> s;
  s.insert(month_day_last{month{2}});
  s.insert(month_day_last{month{2}});
  s.insert(month_day_last{month{4}});
  printf("n=%zu\n", s.size()); }'''),
]
