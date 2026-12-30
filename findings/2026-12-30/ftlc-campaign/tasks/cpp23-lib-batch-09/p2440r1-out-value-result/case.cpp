#include <algorithm>
#include <numeric>
#include <ranges>
#include <type_traits>
#include <cstdio>
int main(){
  using R = std::ranges::out_value_result<int,int>;
  static_assert(std::is_aggregate_v<R>);
  R r{5,6};
  std::printf("out=%d value=%d\n", r.out, r.value);
  auto [a,b] = r;
  std::printf("sb=%d,%d\n",a,b);
  std::ranges::out_value_result<long,long> r2 = r;
  std::printf("conv=%ld,%ld\n", r2.out, r2.value);
  // iota_result is an alias of out_value_result
  static_assert(std::is_same_v<std::ranges::iota_result<int,int>, std::ranges::out_value_result<int,int>>, "iota_result alias");
  int buf[3]={0,0,0};
  static_assert(std::is_same_v<decltype(std::ranges::iota(buf, 0)), std::ranges::out_value_result<int*,int>>, "iota returns out_value_result");
  auto ir = std::ranges::iota(buf, 5);
  std::printf("iota_ret out_off=%d value=%d buf=%d,%d,%d\n", (int)(ir.out-buf), ir.value, buf[0],buf[1],buf[2]);
  std::printf("alias_ok=1\n");
  return 0;
}
