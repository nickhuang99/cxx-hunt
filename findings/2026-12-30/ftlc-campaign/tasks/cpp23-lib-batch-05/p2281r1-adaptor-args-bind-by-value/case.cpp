// P2281R1: range adaptor objects bind arguments by value (views::filter copies its predicate)
#include <ranges>
#include <vector>
#include <cstdio>
struct P { int k; bool operator()(int x) const { return x > k; } };
int main(){
  std::vector<int> v{1,2,3,4};
  P p{2};
  auto ad = std::views::filter(p);
  p.k = 100; // must NOT affect the bound copy
  int s = 0; for (int x : v | ad) s += x;
  auto r = v | std::views::filter(P{3});
  int t = 0; for (int x : r) t += x;
  printf("s=%d t=%d\n", s, t);
}
