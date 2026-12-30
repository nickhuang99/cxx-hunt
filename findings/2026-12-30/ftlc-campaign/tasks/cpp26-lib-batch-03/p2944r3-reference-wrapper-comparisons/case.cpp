#include <functional>
#include <utility>
#include <tuple>
#include <optional>
#include <variant>
#include <cstdio>
// P2944R3: reference_wrapper comparisons + constrained pair/tuple/optional/variant comparisons
int main() {
  int a = 1, b = 2;
  auto ra = std::ref(a), rb = std::ref(b);
  printf("%d %d %d\n", (int)(ra == rb), (int)(ra < rb), (int)(ra == 1));
  printf("%d %d\n", (int)((ra <=> rb) < 0), (int)((ra <=> rb) > 0));
  std::pair<std::reference_wrapper<int>, int> p1{ra, 5}, p2{ra, 5};
  printf("%d %d\n", (int)(p1 == p2), (int)(p1 < p2));
  std::tuple<std::reference_wrapper<int>> t1{ra}, t2{rb};
  printf("%d %d\n", (int)(t1 == t2), (int)(t1 < t2));
  std::optional<std::reference_wrapper<int>> o1{ra}, o2{rb};
  printf("%d %d\n", (int)(o1 == o2), (int)(o1 < o2));
  std::variant<std::reference_wrapper<int>, int> va{ra}, vb{rb};
  printf("%d %d\n", (int)(va == vb), (int)(va < vb));
  return 0;
}
