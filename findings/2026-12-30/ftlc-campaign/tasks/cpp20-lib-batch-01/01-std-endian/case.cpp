#include <bit>
#include <type_traits>
#include <cstdio>
int main() {
  static_assert(std::is_enum_v<std::endian>, "endian must be an enumeration");
  static_assert(std::endian::little != std::endian::big);
  std::endian e = std::endian::native;
  bool scoped = !std::is_convertible_v<std::endian, int>;
  printf("native_little=%d little_ne_big=%d scoped=%d\n",
         (int)(e == std::endian::little), (int)(std::endian::little != std::endian::big),
         (int)scoped);
  return (e == std::endian::little) ? 0 : 1;
}
