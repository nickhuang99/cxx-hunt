#include <concepts>
#include <cstdio>
struct E { E() = default; explicit E(const E&) = default; E(E&&) = default; };
int main() {
  printf("is_convertible=%d copy_constructible=%d\n",
         (int)std::is_convertible_v<E&, E>, (int)std::copy_constructible<E>);
}
