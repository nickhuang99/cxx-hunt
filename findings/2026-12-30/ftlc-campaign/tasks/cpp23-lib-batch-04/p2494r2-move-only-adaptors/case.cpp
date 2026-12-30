#include <ranges>
#include <vector>
#include <memory>
#include <cstdio>
// P2494R2: range adaptors usable with move-only types (movable-box)
int main(){
  struct Mo { int v; Mo(int x):v(x){} Mo(Mo&&)=default; Mo& operator=(Mo&&)=default; Mo(const Mo&)=delete;
              int operator()(int x) const { return x+v; } };
  int s1 = 0; for (int x : std::views::iota(1,4) | std::views::transform(Mo{10})) s1 += x;
  std::vector<std::unique_ptr<int>> v; for (int i=0;i<3;i++) v.push_back(std::make_unique<int>(i));
  int s2 = 0; for (int x : v | std::views::transform([](const std::unique_ptr<int>& p){ return *p; })) s2 += x;
  std::printf("%d %d\n", s1, s2);
}
