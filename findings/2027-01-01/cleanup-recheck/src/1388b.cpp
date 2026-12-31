#include <ranges>
#include <cstdio>
struct MutOnly {
  int d[2] = {1, 2};
  int* begin() { return d; }
  int* end() { return d + 2; }
};
int main() { MutOnly m; auto it = std::ranges::cbegin(m); std::printf("%d\n", *it); }
