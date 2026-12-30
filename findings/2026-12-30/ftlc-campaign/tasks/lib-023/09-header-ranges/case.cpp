#include <ranges>
#include <vector>
#include <cstdio>
#include <algorithm>
#include <string_view>
#include <numeric>
#include <type_traits>
int main(){
  std::vector<int> v{1,2,3,4,5,6};
  auto ev = v | std::views::filter([](int x){ return x % 2 == 0; });
  int s = 0; for (int x : ev) s += x;
  std::printf("filter=%d\n", s);
  auto t = v | std::views::transform([](int x){ return x * x; }) | std::views::take(3);
  std::printf("take="); for (int x : t) std::printf("%d ", x); std::printf("\n");
  std::printf("count=%ld\n", (long)std::ranges::count(v, 3));
  std::ranges::sort(v, std::greater<>{});
  std::printf("sort="); for (int x : v) std::printf("%d", x); std::printf("\n");
  auto it = std::ranges::lower_bound(v, 4, std::greater<>{});
  std::printf("lb=%ld\n", (long)std::distance(v.begin(), it));
  std::printf("dollar=%ld\n", (long)std::ranges::distance(v));
  std::printf("sized=%d empty=%d\n", (int)std::ranges::sized_range<decltype(v)>, (int)std::ranges::empty(v));
  auto iota = std::views::iota(1, 5) | std::views::common;
  int sum = std::accumulate(iota.begin(), iota.end(), 0); std::printf("iota=%d\n", sum);
  std::printf("begin=%d last=%d enddist=%ld\n", *std::ranges::begin(v), *std::prev(std::ranges::end(v)), (long)(std::ranges::end(v) - std::ranges::begin(v)));
  std::string_view sv = "hello"; auto up = sv | std::views::split(' '); int i=0; for (auto p : up) ++i; std::printf("split=%d\n", i);
  std::printf("dangling=%d\n", (int)std::is_same_v<std::ranges::dangling, std::ranges::dangling>);
  std::ranges::borrowed_iterator_t<std::vector<int>&> br = v.begin(); std::printf("borrowed=%d\n", (int)(*br == 6));
  auto rev = std::views::reverse(v); std::printf("rev=%d\n", *rev.begin());
  auto sub = std::ranges::subrange(v.begin(), v.begin()+2); std::printf("subrange=%ld\n", (long)sub.size());
  auto common = std::views::all(v); std::printf("all=%zu\n", common.size());
  std::printf("range_concept=%d view=%d\n", (int)std::ranges::range<std::vector<int>>, (int)std::ranges::view<decltype(std::views::iota(0,3))>);
}
