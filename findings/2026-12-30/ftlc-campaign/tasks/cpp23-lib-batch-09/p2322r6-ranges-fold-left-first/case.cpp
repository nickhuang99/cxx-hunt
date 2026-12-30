#include <algorithm>
#include <vector>
#include <optional>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> v{5,6,7};
  auto r = std::ranges::fold_left_first(v, std::plus{});
  std::printf("has=%d val=%d\n",(int)r.has_value(), r.value_or(-1));
  // first element is the init: 5 then +6 +7 = 18
  auto r2 = std::ranges::fold_left_first(v, [](int a,int b){return a-b;});
  std::printf("sub=%d\n", r2.value_or(-999));
  std::vector<int> e;
  auto r3 = std::ranges::fold_left_first(e, std::plus{});
  std::printf("empty_has=%d\n",(int)r3.has_value());
  std::vector<int> one{42};
  auto r4 = std::ranges::fold_left_first(one, std::plus{});
  std::printf("one=%d\n", r4.value_or(-1));
  return 0;
}
