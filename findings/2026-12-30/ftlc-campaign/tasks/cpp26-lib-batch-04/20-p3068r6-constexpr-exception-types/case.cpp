// P3068R6 constexpr for exception types, e.g. std::bad_alloc, std::bad_cast (C++26)
#include <new>
#include <exception>
#include <typeinfo>
#include <cstdio>
constexpr bool f() {
  try { throw std::bad_alloc(); } catch (const std::exception&) { return true; }
  return false;
}
static_assert(f());
int main() {
  constexpr bool ok = f();
  std::printf("%d %d\n", (int)ok, (int)ok);
}
