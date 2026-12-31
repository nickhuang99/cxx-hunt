#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; auto ev = std::views::enumerate(v);
  int n = 0; for (auto it = ev.begin(); it != ev.end(); ++it) ++n;
  std::printf("%d\n", n); }
