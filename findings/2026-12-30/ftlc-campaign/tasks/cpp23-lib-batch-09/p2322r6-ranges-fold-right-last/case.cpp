#include <algorithm>
#include <vector>
#include <optional>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  auto r = std::ranges::fold_right_last(v, [](int x, int acc){ return x*10+acc; });
  std::printf("has=%d val=%d\n",(int)r.has_value(), r.value_or(-1));
  std::vector<int> e;
  auto r2 = std::ranges::fold_right_last(e, std::plus{});
  std::printf("empty_has=%d\n",(int)r2.has_value());
  std::vector<int> one{7};
  std::printf("one=%d\n", std::ranges::fold_right_last(one, std::plus{}).value_or(-1));
  return 0;
}
