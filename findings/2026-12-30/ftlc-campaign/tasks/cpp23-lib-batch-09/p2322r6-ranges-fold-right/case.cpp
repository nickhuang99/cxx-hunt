#include <algorithm>
#include <vector>
#include <string>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3};
  // fold_right(f, init, r): f(r[0], f(r[1], f(r[2], init)))
  std::string s = std::ranges::fold_right(v, std::string(""), [](int x, std::string acc){ return std::to_string(x)+acc; });
  std::printf("order=%s\n", s.c_str());
  auto d = std::ranges::fold_right(v, 0, [](int x, int acc){ return x - acc; }); // 1-(2-(3-0)) = 2
  std::printf("rminus=%d\n", d);
  std::vector<int> e;
  std::printf("empty=%d\n", std::ranges::fold_right(e, 9, std::plus{}));
  std::printf("iter=%d\n", std::ranges::fold_right(v.begin(), v.end(), 0, std::plus{}));
  constexpr int ce = std::ranges::fold_right(std::vector<int>{1,2,3}, 0, [](int x,int a){return x*10+a;});
  std::printf("constexpr=%d\n", ce);
  return 0;
}
