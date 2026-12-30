#include <ranges>
#include <vector>
#include <string_view>
#include <cstdio>
#include <type_traits>

// ADL-found free begin/end (class type, non-member, non-array)
namespace adl {
struct S { int d[3] = {7, 8, 9}; };
const int* begin(const S& s) { return s.d; }
const int* end(const S& s) { return s.d + 3; }
}

int main() {
  int a[4] = {1, 2, 3, 4};
  std::vector<int> v{5, 6, 7};
  const std::vector<int>& cv = v;
  // borrowed rvalue: string_view specializes enable_borrowed_range
  auto it_sv = std::ranges::begin(std::string_view("xyz"));
  adl::S s;
  // member-begin path, const path, array path, ADL path, borrowed rvalue path
  std::printf("%d %d %d %d %d %c %ld\n",
              *std::ranges::begin(a), *std::ranges::begin(v), *std::ranges::begin(cv),
              (int)(std::ranges::begin(v) == v.begin()),
              *std::ranges::begin(s), *it_sv,
              (long)(std::ranges::end(a) - std::ranges::begin(a)));
  int t1 = std::is_same_v<decltype(std::ranges::begin(a)), int*>;
  int t2 = std::is_same_v<decltype(std::ranges::begin(cv)), std::vector<int>::const_iterator>;
  std::printf("t=%d%d\n", t1, t2);
  return 0;
}
