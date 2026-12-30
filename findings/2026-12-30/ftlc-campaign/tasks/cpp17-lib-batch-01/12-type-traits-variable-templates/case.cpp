// P0006R0 — type traits variable templates: every trait has a `_v` variable template.
#include <cstdio>
#include <type_traits>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
#include <array>
#include <memory>

struct Base { virtual ~Base() = default; virtual int f() = 0; };
struct Derived : Base { int f() override { return 1; } };

int main() {
  static_assert(std::is_same_v<int, int>, "");
  static_assert(!std::is_same_v<int, long>, "");
  static_assert(std::is_integral_v<int>, "");
  static_assert(!std::is_integral_v<double>, "");
  static_assert(std::is_floating_point_v<double>, "");
  static_assert(!std::is_floating_point_v<int>, "");
  static_assert(std::is_const_v<const int>, "");
  static_assert(!std::is_const_v<int>, "");
  static_assert(std::is_pointer_v<int*>, "");
  static_assert(std::is_reference_v<int&>, "");
  static_assert(std::is_lvalue_reference_v<int&>, "");
  static_assert(std::is_rvalue_reference_v<int&&>, "");
  static_assert(std::is_trivially_default_constructible_v<int>, "");
  static_assert(!std::is_trivially_default_constructible_v<std::string>, "");
  static_assert(std::is_nothrow_move_constructible_v<std::unique_ptr<int>>, "");
  static_assert(std::is_base_of_v<Base, Derived>, "");
  static_assert(!std::is_base_of_v<Derived, Base>, "");
  static_assert(std::is_convertible_v<Derived*, Base*>, "");
  static_assert(std::is_constructible_v<std::string, const char*>, "");
  static_assert(!std::is_constructible_v<Base>, "abstract base not constructible");
  static_assert(std::is_destructible_v<Base>, "");
  static_assert(std::is_polymorphic_v<Base>, "");
  static_assert(std::is_abstract_v<Base>, "");
  static_assert(std::is_default_constructible_v<int>, "");
  static_assert(std::is_copy_constructible_v<int>, "");
  static_assert(!std::is_copy_constructible_v<std::unique_ptr<int>>, "");
  static_assert(std::is_unsigned_v<unsigned>, "");
  static_assert(std::is_signed_v<int>, "");
  static_assert(std::is_void_v<void>, "");
  static_assert(std::is_null_pointer_v<std::nullptr_t>, "");
  static_assert(std::is_arithmetic_v<int>, "");
  static_assert(std::is_trivial_v<int>, "");
  static_assert(std::is_standard_layout_v<std::array<int, 3>>, "");

  constexpr bool v1 = std::is_integral_v<long>;
  constexpr bool v2 = std::is_same_v<std::tuple<int, double>, std::tuple<int, double>>;
  using T = std::conditional_t<v1, int, long>;
  std::printf("vt=%d/%d/%d/%d/%d/%d sz=%zu cond=%d aligned=%d\n", (int)v1, (int)v2,
              (int)std::is_pointer_v<void*>, (int)std::is_array_v<int[3]>, (int)std::is_function_v<void()>,
              (int)std::is_void_v<void>, sizeof(T), (int)std::is_same<std::conditional_t<true, int, long>, int>::value,
              (int)std::is_base_of_v<Base, Derived>);
  return 0;
}
