#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{4,5,6};
  std::ranges::ref_view<std::vector<int>> r(v);
  std::printf("%d %d %d %d\n", (int)(r.base().data() == v.data()), (int)r.size(), (int)r.empty(), *r.begin());
  v[0] = 9;
  std::printf("%d\n", *r.begin());
}
