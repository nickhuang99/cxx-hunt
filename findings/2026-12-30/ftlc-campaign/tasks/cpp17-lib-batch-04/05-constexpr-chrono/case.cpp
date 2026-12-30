// P0505R0 constexpr member functions of chrono::duration and chrono::time_point
#include <chrono>
#include <cstdio>
using namespace std::chrono;
constexpr auto d1 = seconds(90);
constexpr auto d2 = d1 + milliseconds(500);
constexpr auto m  = duration_cast<milliseconds>(d2);
constexpr auto s  = duration_cast<seconds>(milliseconds(1500));
constexpr auto mx = seconds::max();
constexpr auto mn = seconds::min();
constexpr auto z  = seconds::zero();
constexpr time_point<steady_clock, seconds> tp(seconds(10));
constexpr auto tp2 = tp + seconds(5);
constexpr auto off = tp2 - tp;
constexpr auto tp3 = tp2.time_since_epoch();
static_assert(m.count() == 90500, "ms");
static_assert(s.count() == 1, "trunc");
static_assert(mx > mn && z.count() == 0, "minmax");
static_assert(off.count() == 5, "sub");
static_assert(tp3.count() == 15, "epoch");
static_assert(tp2 > tp, "cmp");
int main(){
  duration<float, std::milli> f = seconds(2);
  auto neg = -f;
  std::printf("d %lld %lld %d %.1f\n", (long long)m.count(), (long long)off.count(), (int)(tp2>tp), (double)neg.count());
  return 0;
}
