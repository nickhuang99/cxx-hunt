#include <ranges>
#include <memory>
#include <vector>
#include <cstdio>
struct Mo {
  std::unique_ptr<int> p;
  Mo() : p(new int(10)) {}
  Mo(Mo&&) = default;
  Mo& operator=(Mo&&) = default;
  int operator()(int x) const { return x + *p; }
};
int main(){
  std::vector<int> v{1, 2, 3};
  auto r = v | std::views::transform(Mo{});
  int s = 0;
  for (int x : r) s += x;
  printf("%d\n", s);
}
