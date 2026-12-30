#include <generator>
#include <ranges>
#include <vector>
#include <cstdio>
static std::generator<int> nums(){ co_yield 1; co_yield 2; co_yield 3; }
static std::generator<int&> refs(std::vector<int>& v){ for (auto& x : v) co_yield x; }
int main(){
  int s = 0;
  for (int v : nums()) s += v;
  std::vector<int> v{10, 20};
  for (int& x : refs(v)) x += 1;
  printf("%d %d %d %d\n", s, v[0], v[1], (int)std::ranges::input_range<decltype(nums())>);
}
