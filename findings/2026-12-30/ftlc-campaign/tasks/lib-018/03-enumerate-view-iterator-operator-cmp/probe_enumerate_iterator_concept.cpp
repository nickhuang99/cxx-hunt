// probe: enumerate_view::iterator nested types [range.enumerate.iterator]:
//   using iterator_concept = see below;  using iterator_category = see below;
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> v{1, 2, 3};
  auto e = std::views::enumerate(v);
  using I = std::ranges::iterator_t<decltype(e)>;
  std::printf("concept=%d category=%d\n",
              (int)requires { typename I::iterator_concept; },
              (int)requires { typename I::iterator_category; });
}
