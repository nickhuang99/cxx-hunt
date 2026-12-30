#include <optional>
#include <ranges>
#include <cstdio>
int main() { std::optional<int> o{7}, e{}; int s = 0; for (int x : o) s += x;
  std::printf("%d %d %d\n", s, (int)std::ranges::empty(e), (int)std::ranges::distance(o)); }
