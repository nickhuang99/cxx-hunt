#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2};
  bool ok = std::ranges::bidirectional_range<std::vector<int>>;
  std::printf("%d\n", ok ? 1 : 0);
  return 0;
}
