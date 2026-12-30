// P2985R0 std::is_virtual_base_of — type trait for detecting virtual base classes (C++26)
#include <type_traits>
#include <cstdio>
struct V { int v; };
struct D : virtual V {};
struct N {};
struct E : N {};
struct A {};
struct B : A {};
int main() {
  static_assert(std::is_virtual_base_of_v<V, D>);
  static_assert(!std::is_virtual_base_of_v<V, E>);
  static_assert(!std::is_virtual_base_of_v<N, E>);
  static_assert(!std::is_virtual_base_of_v<A, B>);
  std::printf("%d %d %d %d\n", (int)std::is_virtual_base_of<V, D>::value,
              (int)std::is_virtual_base_of_v<V, E>, (int)std::is_virtual_base_of_v<N, E>,
              (int)std::is_virtual_base_of_v<V, const D>);
}
