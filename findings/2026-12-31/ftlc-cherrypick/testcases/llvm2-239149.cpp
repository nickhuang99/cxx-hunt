#include <type_traits>

template <template <> typename... Args>
concept C = (std::is_integral_v<Args<>> && ...);
template <template <> typename... Args>
void foo()
  requires C<Args...>
{
  foo();
}
