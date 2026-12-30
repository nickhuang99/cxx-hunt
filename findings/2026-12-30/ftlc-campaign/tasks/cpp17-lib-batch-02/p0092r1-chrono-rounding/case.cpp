// P0092R1 — rounding functions for std::chrono::duration and std::chrono::time_point
// ISO: [time.round] (draft: /mnt/sda3/diabloforum/cxx-2026-12-02/  time.duration / time.point)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono.html, chrono/duration.html
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  auto d = milliseconds(2500);
  std::printf("%lld %lld %lld\n", (long long)floor<seconds>(d).count(), (long long)ceil<seconds>(d).count(), (long long)round<seconds>(d).count());
  auto dn = milliseconds(-2500);
  std::printf("%lld %lld %lld\n", (long long)floor<seconds>(dn).count(), (long long)ceil<seconds>(dn).count(), (long long)round<seconds>(dn).count());
  // boundary: exact halfway positive/negative, zero, exact multiple
  auto tie = milliseconds(1500), tien = milliseconds(-1500);
  std::printf("%lld %lld %lld\n", (long long)floor<seconds>(tie).count(), (long long)ceil<seconds>(tie).count(), (long long)round<seconds>(tie).count());
  std::printf("%lld %lld %lld\n", (long long)floor<seconds>(tien).count(), (long long)ceil<seconds>(tien).count(), (long long)round<seconds>(tien).count());
  auto z = milliseconds(0);
  std::printf("%lld %lld %lld\n", (long long)floor<seconds>(z).count(), (long long)ceil<seconds>(z).count(), (long long)round<seconds>(z).count());
  auto exact = seconds(3);
  std::printf("%lld %lld %lld\n", (long long)floor<seconds>(exact).count(), (long long)ceil<seconds>(exact).count(), (long long)round<seconds>(exact).count());
  // time_point overloads (P0092R1 section 3: floor/ceil/round for time_point)
  auto tp = time_point<system_clock, milliseconds>(milliseconds(1750));
  auto tpn = time_point<system_clock, milliseconds>(milliseconds(-1750));
  std::printf("%lld %lld %lld\n", (long long)floor<seconds>(tp).time_since_epoch().count(),
              (long long)ceil<seconds>(tp).time_since_epoch().count(), (long long)round<seconds>(tp).time_since_epoch().count());
  std::printf("%lld %lld %lld\n", (long long)floor<seconds>(tpn).time_since_epoch().count(),
              (long long)ceil<seconds>(tpn).time_since_epoch().count(), (long long)round<seconds>(tpn).time_since_epoch().count());
  // P0092R1 makes them constexpr
  constexpr auto cd = round<seconds>(milliseconds(1500));
  static_assert(cd.count() == 2, "");
  constexpr auto cf = floor<seconds>(milliseconds(-1));
  static_assert(cf.count() == -1, "");
  constexpr auto cc = ceil<seconds>(milliseconds(-1));
  static_assert(cc.count() == 0, "");
  return 0;
}
