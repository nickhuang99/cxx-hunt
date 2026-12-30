// transform_view::iterator comparison (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/transform_view/iterator/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; auto tv = v | std::views::transform([](int x){ return x+1; });
  auto a = tv.begin(); auto b = a; ++b;
  printf("%d %d %d\n", (int)(a==tv.begin()), (int)(a!=b), (int)(a<b)); return 0; }
