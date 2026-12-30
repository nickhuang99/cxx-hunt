// P1223R5 ranges::find_last / find_last_if / find_last_if_not
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,2,1};
  auto a = std::ranges::find_last(v, 2);
  auto b = std::ranges::find_last_if(v, [](int x){ return x % 2 == 0; });
  auto c = std::ranges::find_last_if_not(v, [](int x){ return x != 1; });
  auto d = std::ranges::find_last(v, 77);
  printf("a=%ld b=%ld c=%ld d_empty=%d\n", (long)(a.begin() - v.begin()), (long)(b.begin() - v.begin()),
         (long)(c.begin() - v.begin()), (int)d.empty());
  printf("val=%d front=%d\n", *a.begin(), a.front());
  return 0;
}
