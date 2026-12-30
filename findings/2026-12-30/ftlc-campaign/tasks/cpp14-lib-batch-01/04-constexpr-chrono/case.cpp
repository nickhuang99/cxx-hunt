// N3469 — constexpr for <chrono> (C++14): duration/time_point/duration_cast usable in
// constant expressions.
#include <chrono>
#include <cstdio>

using namespace std::chrono;

constexpr seconds s(5);
constexpr milliseconds ms = duration_cast<milliseconds>(s);
static_assert(ms.count() == 5000, "duration_cast in constexpr");

constexpr microseconds us = duration_cast<microseconds>(seconds(2));
static_assert(us.count() == 2000000, "nested unit conversion");

constexpr auto sum = seconds(3) + milliseconds(250);
static_assert(sum.count() == 3250, "duration + duration");
constexpr auto diff = seconds(10) - seconds(4);
static_assert(diff.count() == 6, "duration - duration");

constexpr duration<double> d = milliseconds(1500);
static_assert(d.count() == 1.5, "implicit conversion to floating duration");
constexpr duration<double, std::ratio<60>> mins = d;  // 1.5 s = 0.025 min
static_assert(mins.count() > 0.0249 && mins.count() < 0.0251, "ratio-aware conversion");

constexpr bool lt = seconds(1) < milliseconds(1000 + 1);
static_assert(lt, "comparison in constexpr");
constexpr bool eq = seconds(1) == milliseconds(1000);
static_assert(eq, "equality in constexpr");

constexpr milliseconds neg = -milliseconds(500);
static_assert(neg.count() == -500, "unary minus constexpr");

constexpr time_point<system_clock, milliseconds> tp(milliseconds(2500));
constexpr auto tp2 = tp + seconds(2);
static_assert(tp2.time_since_epoch().count() == 4500, "time_point + duration");
constexpr auto span = tp2 - tp;
static_assert(span.count() == 2000, "time_point - time_point");

constexpr duration<int, std::ratio<1, 3>> thirds(7);
static_assert(duration_cast<seconds>(thirds).count() == 2, "duration_cast truncation");

int main() {
  std::printf("%lld %lld %lld %.1f %d %d\n", (long long)ms.count(), (long long)us.count(),
              (long long)sum.count(), d.count(), (int)eq, (int)tp2.time_since_epoch().count());
  return 0;
}
