#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto ev = std::views::enumerate(v);
  std::printf("%ld %ld\n", (long)(ev.end() - ev.begin()), (long)(ev.begin() - ev.end())); }
