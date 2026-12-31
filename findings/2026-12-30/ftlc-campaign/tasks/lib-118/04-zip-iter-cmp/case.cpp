#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{4,5,6}; auto z = std::views::zip(a, b);
  auto p = z.begin(), q = z.begin()+1;
  std::printf("%d %d %d\n", (int)(p==p), (int)(p!=q), (int)((p<=>q)<0)); }
