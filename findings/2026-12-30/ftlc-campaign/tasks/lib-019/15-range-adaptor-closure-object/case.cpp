#include <ranges>
#include <cstdio>
#include <utility>
struct Twice : std::ranges::range_adaptor_closure<Twice> {
  template<std::ranges::viewable_range R>
  auto operator()(R&& r) const {
    return std::views::transform(std::forward<R>(r), [](int x) { return x * 2; });
  }
};
struct TakeN : std::ranges::range_adaptor_closure<TakeN> {
  int n;
  explicit TakeN(int k) : n(k) {}
  template<std::ranges::viewable_range R>
  auto operator()(R&& r) const {
    return std::views::take(std::forward<R>(r), n);
  }
};
int main() {
  for (int x : std::views::iota(1, 6) | Twice{} | TakeN{2}) printf("%d ", x);
  printf("\n");
  auto chain = TakeN{3} | Twice{};
  for (int x : std::views::iota(1, 10) | chain) printf("%d ", x);
  printf("\n");
  // closure applied directly to a range (f(R) == R | f)
  auto c = Twice{};
  for (int x : c(std::views::iota(1, 4))) printf("%d ", x);
  printf("\n");
}
