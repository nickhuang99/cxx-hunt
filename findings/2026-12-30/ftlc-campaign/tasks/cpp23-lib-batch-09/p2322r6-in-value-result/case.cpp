#include <algorithm>
#include <ranges>
#include <type_traits>
#include <cstdio>
int main(){
  using R = std::ranges::in_value_result<int,int>;
  static_assert(std::is_aggregate_v<R>);
  R r{1,2};
  std::printf("in=%d value=%d\n", r.in, r.value);
  auto [a,b] = r;
  std::printf("sb=%d,%d\n",a,b);
  // conversion operator (1)
  std::ranges::in_value_result<long,long> r2 = r;
  std::printf("conv=%ld,%ld\n", r2.in, r2.value);
  // deduction guide
  std::ranges::in_value_result d{3, 4.5};
  static_assert(std::is_same_v<decltype(d), std::ranges::in_value_result<int,double>>, "ctad");
  std::printf("ctad=%d,%.1f\n", d.in, d.value);
  // no_unique_address / triviality
  static_assert(std::is_trivially_copyable_v<R>);
  static_assert(sizeof(std::ranges::in_value_result<int,char>) <= 8);
  std::printf("size=%zu\n", sizeof(R));
  return 0;
}
