// probe: typed bit_xor<int> must convert both arguments to int (T) before applying ^
// standard: [bitwise.operations.xor]/1  constexpr T operator()(const T& x, const T& y) const;
#include <cstdio>
#include <functional>
int main() {
  std::printf("typed=%d %d\n", std::bit_xor<int>{}(1.5, 2.5), std::bit_xor<int>{}(0xFF, 0x0F));
  return 0;
}
