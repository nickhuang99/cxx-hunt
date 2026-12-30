// probe: typed logical_and<int> must convert both arguments to int (T) before &&
// standard: [logical.operations]/1  constexpr bool operator()(const T& x, const T& y) const;
#include <cstdio>
#include <functional>
int main() {
  std::printf("typed=%d %d trans=%d %d\n",
              std::logical_and<int>{}(0.5, 0.5), std::logical_and<int>{}(0.5, 0.0),
              std::logical_and<>{}(0.5, 0.5), std::logical_and<>{}(0.5, 0.0));
  return 0;
}
