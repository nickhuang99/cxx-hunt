#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2};
  auto t = std::views::transform(v, [](int x){ return x; });
  auto a = t.begin(), b = t.begin();
  ++b;
  std::printf("%d %d %d\n", (int)(a == t.begin()), (int)(a != b), (int)(a < b));
}
