#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<std::pair<int,int>> v{{10,1},{20,2},{30,3}};
  auto e = std::views::elements<1>(v);
  auto it = e.begin();
  std::printf("%d %d\n", it[0], it[2]);
}
