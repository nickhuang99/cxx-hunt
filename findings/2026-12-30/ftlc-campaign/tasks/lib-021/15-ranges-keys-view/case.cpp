#include <ranges>
#include <vector>
#include <map>
#include <cstdio>
#include <type_traits>
int main(){
  std::vector<std::pair<int,double>> v{{1,1.5},{2,2.5}};
  auto kv = std::views::keys(v);
  static_assert(std::is_same_v<decltype(kv),
      std::ranges::elements_view<std::ranges::ref_view<std::vector<std::pair<int,double>>>, 0>>);
  int s = 0; for (int k : kv) s += k;
  std::map<int,int> m{{1,10},{2,20},{3,30}};
  int ksum = 0; for (const int& k : std::views::keys(m)) ksum += k;
  std::printf("%d %d\n", s, ksum);
}
