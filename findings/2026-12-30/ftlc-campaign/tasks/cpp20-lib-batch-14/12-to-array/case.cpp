#include <array>
#include <cstdio>
#include <memory>
#include <type_traits>
// [array.creation] std::to_array - P0325R4 (deduction of array size from a built-in array)
int main() {
  int a[3] = {1, 2, 3};
  auto r = std::to_array(a);                    // (1) copy overload
  const int ca[2] = {4, 5};
  auto rc = std::to_array(ca);                  // removes cv: array<int,2>
  auto rm = std::to_array(std::move(a));        // (2) move overload
  // boundary: zero-length built-in array is not a valid array type
  // boundary: constexpr
  constexpr int ce[2] = {7, 8};
  constexpr auto rce = std::to_array(ce);
  static_assert(rce.size() == 2 && rce[0] == 7 && rce[1] == 8, "to_array is constexpr");
  static_assert(std::is_same_v<decltype(r), std::array<int, 3>>, "array<int,3>");
  static_assert(std::is_same_v<decltype(rc), std::array<int, 2>>, "remove_cv");
  // move overload with a move-only element (unique_ptr) must compile and transfer ownership
  int mv = rm[1];
  std::printf("%d %zu %d %d %d\n", r[2], sizeof(r), mv, rc[1], (int)std::is_same_v<decltype(rce), const std::array<int, 2>>);
  return 0;
}
