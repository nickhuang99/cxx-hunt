#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<int> v{10, 20, 30, 40};
  auto e = std::views::enumerate(v);
  auto a = e.begin();
  auto b = a;
  ++b;
  std::printf("eq0=%d ne0=%d eq1=%d ne1=%d\n",
              (int)(a == a), (int)(a != a), (int)(a == b), (int)(a != b));
  std::printf("lt=%d le=%d gt=%d ge=%d cmp=%d cmp2=%d\n",
              (int)(a < b), (int)(a <= b), (int)(a > b), (int)(a >= b),
              (int)((a <=> b) < 0), (int)((b <=> a) > 0));
  auto c = b + 2;
  std::printf("adv_cmp=%d eq_self=%d\n", (int)(b < c), (int)(a == e.begin()));
  // member types [range.enumerate.iterator]: iterator_concept / iterator_category
  using I = std::ranges::iterator_t<decltype(e)>;
  std::printf("iterator_concept=%d iterator_category=%d\n",
              (int)requires { typename I::iterator_concept; },
              (int)requires { typename I::iterator_category; });
}
