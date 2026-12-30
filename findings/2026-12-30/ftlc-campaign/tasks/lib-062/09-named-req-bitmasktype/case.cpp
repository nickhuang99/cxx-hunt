#include <iostream>
#include <cstdint>
// named requirement BitmaskType: | & ^ ~ on enum
enum class Mask : unsigned { Read = 1, Write = 2 };
constexpr Mask operator|(Mask a, Mask b) { return static_cast<Mask>(unsigned(a) | unsigned(b)); }
int main() {
  Mask m = Mask::Read | Mask::Write;
  std::cout << (unsigned(m) == 3) << "\n";
  return unsigned(m) == 3 ? 0 : 1;
}
