#include <ranges>
#include <vector>
#include <forward_list>
#include <array>
#include <type_traits>
#include <cstdio>

// disable_sized_range opt-out specialization: member size() exists but type says not sized
struct OddSized {
  std::forward_list<int> d;
  unsigned long size() const { return 0; }
  std::forward_list<int>::iterator begin() { return d.begin(); }
  std::forward_list<int>::iterator end() { return d.end(); }
};
template <> inline constexpr bool std::ranges::disable_sized_range<OddSized> = true;

// member size
struct HasSize { unsigned long size() const { return 2; } int* begin() { return nullptr; } int* end() { return nullptr; } };
// sized sentinel
struct PtrPair { int* a = nullptr; int* b = nullptr; };
inline int* begin(PtrPair p) { return p.a; }
inline int* end(PtrPair p) { return p.b; }

int main() {
  std::vector<int> v(4);
  int a[5] = {};
  static_assert(std::ranges::sized_range<std::vector<int>>);
  static_assert(std::ranges::sized_range<int (&)[5]>);
  static_assert(std::ranges::sized_range<HasSize>);
  static_assert(!std::ranges::sized_range<OddSized>);
  static_assert(std::ranges::sized_range<PtrPair>);
  static_assert(std::ranges::disable_sized_range<OddSized>);
  static_assert(!std::ranges::sized_range<int>);
  std::printf("%zu %zu\n", (std::size_t)std::ranges::size(v), (std::size_t)std::ranges::size(a));
  return 0;
}
