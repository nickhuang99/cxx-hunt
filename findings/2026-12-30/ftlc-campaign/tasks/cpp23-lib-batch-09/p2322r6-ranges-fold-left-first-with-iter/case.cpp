#include <algorithm>
#include <vector>
#include <optional>
#include <ranges>
#include <type_traits>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  auto r = std::ranges::fold_left_first_with_iter(v, std::plus{});
  std::printf("has=%d val=%d in_is_end=%d\n",(int)r.value.has_value(), r.value.value_or(-1), (int)(r.in==v.end()));
  static_assert(std::is_same_v<decltype(r), std::ranges::in_value_result<std::vector<int>::iterator,std::optional<int>>>, "ret type");
  std::vector<int> e;
  auto r2 = std::ranges::fold_left_first_with_iter(e, std::plus{});
  std::printf("empty_has=%d in_eq_begin=%d\n",(int)r2.value.has_value(), (int)(r2.in==e.begin()));
  return 0;
}
