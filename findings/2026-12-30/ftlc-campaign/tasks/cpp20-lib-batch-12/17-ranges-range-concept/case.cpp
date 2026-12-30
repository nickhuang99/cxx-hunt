#include <ranges>
#include <vector>
#include <type_traits>
#include <cstdio>

// minimal range: member begin/end
struct Min { int* begin(); int* end(); };
// not a range: no begin/end
struct NoRange {};
// ADL range
namespace ns { struct S { int a[2]; }; int* begin(S& s) { return s.a; } int* end(S& s) { return s.a + 2; } }
// begin returning non-iterator (void) -> not a range because ranges::begin is ill-formed
struct BadBegin { void begin(); void end(); };

int main() {
  static_assert(std::ranges::range<Min>);
  static_assert(!std::ranges::range<NoRange>);
  static_assert(std::ranges::range<ns::S>);
  static_assert(!std::ranges::range<BadBegin>);
  static_assert(std::ranges::range<int (&)[3]>);
  static_assert(std::ranges::range<std::vector<int>>);
  static_assert(!std::ranges::range<int>);
  static_assert(!std::ranges::range<void*>);
  std::printf("%d%d%d\n", (int)std::ranges::range<Min>, (int)std::ranges::range<std::vector<int>>, (int)std::ranges::range<int>);
  return 0;
}
