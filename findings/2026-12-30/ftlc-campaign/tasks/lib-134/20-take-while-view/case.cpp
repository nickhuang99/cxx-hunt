#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,1,2};
  auto t = std::views::take_while(v, [](int x){ return x < 3; });
  int s = 0; for (int x : t) s += x;
  std::printf("s=%d\n", s);
}
