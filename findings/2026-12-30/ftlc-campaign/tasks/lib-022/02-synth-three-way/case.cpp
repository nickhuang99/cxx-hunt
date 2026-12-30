// synth-three-way (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/standard_library/synth-three-way.html
#include <compare>
#include <algorithm>
#include <array>
#include <functional>
#include <cstdio>
struct OnlyLess { int v; };
bool operator<(const OnlyLess& a, const OnlyLess& b){ return a.v < b.v; }
struct WithSpaceship { int v; auto operator<=>(const WithSpaceship&) const = default; };
int main(){
  OnlyLess l[3] = {{3},{9},{4}};
  WithSpaceship s[3] = {{3},{9},{4}};
  OnlyLess* lm = std::ranges::max_element(l, std::less<>{});
  WithSpaceship* sm = std::ranges::max_element(s);
  std::array<OnlyLess,2> a1{OnlyLess{1}, OnlyLess{2}}, a2{OnlyLess{1}, OnlyLess{5}};
  printf("%d %d %d %d\n", lm->v, sm->v, (int)(a1 < a2), (int)(a2 <= a1));
  return 0; }
