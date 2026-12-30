#include <bit>

constexpr auto c = (char)('A'&~0x1);
constexpr bool A = std::bit_cast<bool>(c);
static_assert(!A);
bool t = A;
int main()
{
  char c1 = c;
  bool t1 = std::bit_cast<bool>(c1);
  __builtin_printf("%s\n", A ? "true" : "false");
  __builtin_printf("%s\n", t ? "true" : "false");
  __builtin_printf("%s\n", t1 ? "true" : "false");
}
