#include <ranges>
#include <vector>
#include <cstdio>
#include <type_traits>

int main() {
  int a[6] = {};
  std::vector<int> v(4);
  auto s1 = std::ranges::ssize(a);
  auto s2 = std::ranges::ssize(v);
  static_assert(std::is_signed_v<decltype(s1)> && std::is_signed_v<decltype(s2)>);
  // Signed is the signed counterpart of size_t/unsigned long -> ptrdiff_t (or long on LP64)
  static_assert(sizeof(decltype(s1)) == sizeof(std::ptrdiff_t));
  std::printf("%ld %ld %d\n", (long)s1, (long)s2,
              std::is_same_v<decltype(s1), std::make_signed_t<decltype(std::ranges::size(a))>>);
  return 0;
}
