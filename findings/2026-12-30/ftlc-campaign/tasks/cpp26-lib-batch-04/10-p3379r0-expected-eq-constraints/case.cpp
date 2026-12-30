// P3379R0 Constraining std::expected equality operators (C++26)
#include <expected>
#include <concepts>
#include <cstdio>
struct NoEq { int v; bool operator==(const NoEq&) const = delete; };
int main() {
  std::expected<int, int> x{1}, y{2};
  std::expected<int, int> e{std::unexpect, 3};
  std::printf("%d %d %d %d\n", (int)(x == y), (int)(x == 1),
              (int)(e == std::unexpected(3)),
              (int)std::equality_comparable<std::expected<NoEq, int>>);
}
