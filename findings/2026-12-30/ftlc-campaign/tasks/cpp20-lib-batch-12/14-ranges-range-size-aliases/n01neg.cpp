// negative probe: range_value_t on a non-range type must be a substitution failure
// (gcc/clang: no matching template; used inside a requires-expression it must be false)
#include <ranges>
#include <type_traits>
struct NotARange {};
template <class R> concept has_value_t = requires { typename std::ranges::range_value_t<R>; };
int main() {
  static_assert(!has_value_t<NotARange>);
  std::printf("%d\n", (int)std::is_same_v<std::ranges::range_value_t<int[3]>, int>);
  return 0;
}
