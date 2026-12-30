#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

int main() {
  int a[4] = {10, 20, 30, 40};
  std::vector<int> v{1, 2, 3};
  auto rb = std::ranges::rbegin(a);
  auto re = std::ranges::rend(a);
  auto rbv = std::ranges::rbegin(v);
  auto rev = std::ranges::rend(v);
  int sum = 0;
  for (auto it = rb; it != re; ++it) sum = sum * 10 + *it;
  int sumv = 0;
  for (auto it = rbv; it != rev; ++it) sumv = sumv * 10 + *it;
  std::printf("%d %d %d %d %ld\n", *rb, sum, sumv, (int)(rev == v.rend()),
              (long)(re - rb));
  return 0;
}
