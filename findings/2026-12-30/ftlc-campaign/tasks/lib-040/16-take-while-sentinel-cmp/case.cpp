// take_while_view::sentinel operator== (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/take_while_view/sentinel/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,10,4}; auto tv = v | std::views::take_while([](int x){ return x<5; });
  int s=0; for (auto it = tv.begin(); it != tv.end(); ++it) s += *it;
  printf("%d\n", s); return 0; }
