#include <ranges>
#include <vector>
#include <cstdio>
#include <utility>
int main() {
  std::vector<int> v{1, 2, 3, 4};
  auto sq = [](int x) { return x * x; };
  auto tr = std::views::transform;
  auto r1 = tr(v, sq);
  auto r2 = std::views::transform(sq)(v);
  const auto& ctr = tr;
  auto r3 = ctr(v, sq);
  std::vector<int> v2{1, 2, 3, 4};
  auto r4 = std::move(tr)(v2, sq);   // move the ADAPTOR, not the range
  int s = 0;
  for (int x : r1) s += x; printf("%d", s);
  s = 0;
  for (int x : r2) s += x; printf(" %d", s);
  s = 0;
  for (int x : r3) s += x; printf(" %d", s);
  s = 0;
  for (int x : r4) s += x; printf(" %d\n", s);
  // adaptor applied to a view, and ::filter closure with bound predicate
  auto odd = std::views::filter([](int x) { return x % 2 != 0; });
  auto r5 = std::views::iota(1, 6) | odd | std::views::transform(sq);
  for (int x : r5) printf("%d ", x);
  printf("\n");
}
