// P1642R11 Freestanding Library: Easy <utility>, <ranges>, <iterator>
// Hosted translation: headers available and usable; freestanding asks for -ffreestanding.
#include <utility>
#include <ranges>
#include <iterator>
#include <cstdio>
int main(){
  int a[4]={4,1,3,2};
  auto v = std::ranges::subrange(std::begin(a), std::end(a));
  int n=0; for(int x: v) n+=x;
  std::pair<int,int> p = std::make_pair(1,2);
  std::swap(p.first, p.second);
  printf("sum=%d swap=%d,%d dist=%td\n", n, p.first, p.second, std::ranges::distance(v));
  return 0;
}
