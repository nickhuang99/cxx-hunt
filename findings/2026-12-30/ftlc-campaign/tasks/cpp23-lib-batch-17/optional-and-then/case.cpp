// cpp23-lib-batch-17 / optional::and_then (P0798R8 [optional.monadic] utility/optional/and then) — positive path
#include <optional>
#include <string>
#include <cstdio>
int main() {
  std::optional<int> o(21), e;
  const std::optional<int> co(5);
  auto a = o.and_then([](int x) { return std::optional<int>(x * 2); });
  auto b = e.and_then([](int x) { return std::optional<int>(x * 2); });
  auto c = std::move(o).and_then([](int&& x) { return std::optional<std::string>(std::to_string(x)); });
  auto d = co.and_then([](const int& x) { return std::optional<int>(x + 1); });
  std::printf("a=%d b_has=%d c=%s d=%d o_moved=%d\n", *a, (int)b.has_value(), c->c_str(), *d, (int)o.has_value());
  auto ch = std::optional<int>(1).and_then([](int x) { return std::optional<int>(x + 1); })
             .and_then([](int x) { return std::optional<int>(x * 10); });
  std::printf("chain=%d\n", *ch);
}
