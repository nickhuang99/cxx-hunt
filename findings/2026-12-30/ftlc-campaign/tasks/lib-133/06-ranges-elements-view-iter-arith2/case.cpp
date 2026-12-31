#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<std::pair<int,int>> v{{10,1},{20,2},{30,3}};
  auto e = std::views::elements<0>(v);
  auto it = e.begin();
  it += 1;
  auto it2 = it + 1;
  std::printf("%d %d %d\n", *it, *it2, *std::prev(it2));
}
