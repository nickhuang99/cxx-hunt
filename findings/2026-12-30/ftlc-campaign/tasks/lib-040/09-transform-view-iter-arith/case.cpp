// transform_view::iterator arithmetic (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/transform_view/iterator/operator_arith2.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto tv = v | std::views::transform([](int x){ return x*10; });
  auto it = tv.begin(); it += 2; auto it2 = it - 1;
  printf("%d %d %d\n", *it, *it2, (int)((it+1)-it)); return 0; }
