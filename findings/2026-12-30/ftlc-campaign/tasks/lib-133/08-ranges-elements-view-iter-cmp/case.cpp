#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<std::pair<int,int>> v{{1,2},{3,4}};
  auto e = std::views::elements<0>(v);
  auto a = e.begin(), b = e.begin();
  ++b;
  std::printf("eq=%d ne=%d lt=%d\n", (int)(a == e.begin()), (int)(a != b), (int)(a < b));
}
