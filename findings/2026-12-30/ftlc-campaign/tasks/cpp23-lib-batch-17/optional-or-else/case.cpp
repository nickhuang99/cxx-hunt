// cpp23-lib-batch-17 / optional::or_else (P0798R8 [optional.monadic] utility/optional/or else) — positive path
#include <optional>
#include <cstdio>
int main() {
  std::optional<int> o(42), e;
  auto a = o.or_else([] { return std::optional<int>(0); });   // keeps 42, f not called
  auto b = e.or_else([] { return std::optional<int>(7); });   // 7
  auto c = std::move(e).or_else([&] { return std::optional<int>(std::move(o)); }); // 42 moved
  int calls = 0;
  auto d = std::optional<int>(9).or_else([&] { ++calls; return std::optional<int>(0); });
  auto f = e.or_else([]() -> std::optional<int> { return std::nullopt; });
  std::printf("a=%d b=%d c=%d calls=%d d=%d moved_from=%d f_has=%d\n",
              *a, *b, *c, calls, *d, *o, (int)f.has_value());
}
