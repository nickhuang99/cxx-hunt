#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

struct WithData { int d[3] = {1, 2, 3}; int* data() { return d; } const int* data() const { return d; } };
struct Contig { int d[4] = {4, 5, 6, 7}; int* begin() { return d; } int* end() { return d + 4; } };

int main() {
  int a[3] = {1, 2, 3};
  std::vector<int> v{9, 8};
  WithData wd;
  Contig ct;
  contig_only:
  std::printf("%d %d %d %d %d\n",
              *std::ranges::data(a), *std::ranges::data(v), *std::ranges::data(wd),
              *std::ranges::data(ct),
              (int)(std::ranges::data(a) == a));
  static_assert(std::is_same_v<decltype(std::ranges::data(a)), int*>);
  static_assert(std::is_same_v<decltype(std::ranges::data(ct)), int*>);
  const int* cp = std::ranges::data(a);
  std::printf("%d %ld\n", *cp, (long)(&a[2] - std::ranges::data(a)));
  return 0;
}
