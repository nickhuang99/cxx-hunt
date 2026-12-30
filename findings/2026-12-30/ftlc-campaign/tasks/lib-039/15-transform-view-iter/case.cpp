// transform_view::iterator (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/transform_view/iterator.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto tv = v | std::views::transform([](int x){ return x*x; });
  auto it = tv.begin(); int a=*it; ++it; int b=*it; int c = it[1]; printf("%d %d %d\n", a, b, c); return 0; }
