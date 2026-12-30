#include <algorithm>
#include <vector>
#include <ranges>
#include <type_traits>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4};
  auto r = std::ranges::fold_left_with_iter(v, 0, std::plus{});
  std::printf("val=%d in_is_end=%d\n", r.value, (int)(r.in==v.end()));
  static_assert(std::is_same_v<decltype(r), std::ranges::in_value_result<std::vector<int>::iterator,int>>, "ret type");
  auto [it, val] = r;
  std::printf("sb_val=%d sb_off=%ld\n", val, (long)(it-v.begin()));
  std::vector<int> e;
  auto r2 = std::ranges::fold_left_with_iter(e, 5, std::plus{});
  std::printf("empty_val=%d empty_in_eq_begin=%d\n", r2.value, (int)(r2.in==e.begin()));
  return 0;
}
