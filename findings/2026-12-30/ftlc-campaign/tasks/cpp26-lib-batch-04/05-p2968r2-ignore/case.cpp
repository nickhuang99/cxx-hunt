// P2968R2 (DR11) Formal specification of the type of std::ignore (C++26; DR to C++11/14)
#include <tuple>
#include <type_traits>
#include <cstdio>
int main() {
  std::ignore = 42;
  const int ci = 7;
  std::ignore = ci;
  int x = 0;
  std::tie(std::ignore, x) = std::tuple{1, 2};
  constexpr auto r = (std::ignore = 5);
  (void)r;
  std::printf("%d %d %d %d\n", x, (int)std::is_reference_v<decltype(std::ignore)>,
              (int)std::is_const_v<std::remove_reference_t<decltype(std::ignore)>>,
              (int)std::is_class_v<std::remove_cvref_t<decltype(std::ignore)>>,
              (int)std::is_trivially_copyable_v<std::remove_cvref_t<decltype(std::ignore)>>);
}
