#include <type_traits>
#include <cstdio>
int main() {
  static_assert(std::is_same_v<std::remove_cvref_t<const int&>, int>);
  static_assert(std::is_same_v<std::remove_cvref_t<volatile int&&>, int>);
  static_assert(std::is_same_v<std::remove_cvref_t<int[3]>, int[3]>);
  static_assert(std::is_same_v<std::remove_cvref_t<void()>, void()>);
  static_assert(std::is_same_v<std::remove_cvref<const int&>::type, int>);
  printf("ok\n");
  return 0;
}
