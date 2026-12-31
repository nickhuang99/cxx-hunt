#include <cstddef>

double g(int);

template <size_t X>
struct M {};

template <class... T>
using make_M = M<sizeof...(T)>;

template <class... T>
auto f(T&&... x)
  -> make_M<decltype(g(x))...>
{
  using _noop = int[];
  (void)_noop { ((void)x, 0)... };
  return {};
}

auto m = f(12, 34);
