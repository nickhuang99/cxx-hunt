#include <ranges>
#include <vector>
#include <compare>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5,6,7};
  auto ch = v | std::views::chunk(3);
  auto a = ch.begin(); auto b = a; ++b;
  auto c = a <=> b;
  std::printf("cmp=%d\n", c < 0 ? -1 : c > 0 ? 1 : 0);
  return 0;
}
