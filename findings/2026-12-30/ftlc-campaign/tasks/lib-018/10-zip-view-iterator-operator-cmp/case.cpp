#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<int> a{1, 2, 3, 4}, b{10, 20, 30};
  std::list<char> l{'w', 'x', 'y'};
  auto z = std::views::zip(a, b);
  auto i = z.begin();
  auto j = i;
  ++j;
  std::printf("eq=%d ne=%d lt=%d le=%d gt=%d ge=%d cmp=%d\n",
              (int)(i == j), (int)(i != j), (int)(i < j), (int)(i <= j), (int)(i > j), (int)(i >= j),
              (int)((i <=> j) < 0));
  std::printf("self=%d strong=%d\n", (int)(i == i),
              (int)std::is_same_v<decltype(i <=> j), std::strong_ordering>);
  auto zl = std::views::zip(a, l);
  auto li = zl.begin();
  auto lj = li;
  ++lj;
  std::printf("list ez=%d lj=%d\n", (int)(li == lj), (int)(li != lj));
  std::printf("list_end=%d %d\n", (int)(li == zl.end()), (int)(zl.end() == lj));
}
