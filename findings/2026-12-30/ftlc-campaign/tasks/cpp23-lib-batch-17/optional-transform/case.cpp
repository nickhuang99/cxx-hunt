// cpp23-lib-batch-17 / optional::transform (P0798R8 [optional.monadic] utility/optional/transform) — positive path
#include <optional>
#include <string>
#include <cstdio>
int main() {
  std::optional<int> o(3), e;
  const std::optional<int> co(4);
  auto a = o.transform([](int x) { return x * 2; });            // optional<int>
  auto b = e.transform([](int x) { return x * 2; });            // empty optional<int>
  auto c = std::move(o).transform([](int&& x) { return std::string("v") + std::to_string(x); });
  auto d = co.transform([](const int& x) { return x + 100L; }); // optional<long>
  static_assert(std::is_same_v<decltype(a), std::optional<int>>);
  static_assert(std::is_same_v<decltype(c), std::optional<std::string>>);
  static_assert(std::is_same_v<decltype(d), std::optional<long>>);
  std::printf("a=%d b_has=%d c=%s d=%ld o_moved=%d chain=%d\n", *a, (int)b.has_value(), c->c_str(), *d, (int)o.has_value(),
    *std::optional<int>(5).transform([](int x){return x+1;}).transform([](int x){return x*3;}));
}
