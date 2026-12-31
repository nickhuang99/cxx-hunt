#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; auto ev = std::views::enumerate(v);
  auto a = ev.begin(), b = ev.begin();
  ++b;
  std::printf("%d %d %d\n", (int)(a==b), (int)(a!=b), (int)((a<=>b)<0)); }
