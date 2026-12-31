#include <span>
#include <type_traits>
#include <cstddef>
int main() {
  int a[5]{};
  std::span s{std::begin(a), std::integral_constant<std::size_t, 3>{}};
  static_assert(std::is_same_v<decltype(s), std::span<int, 3>>);
  return (int)s.size();
}
