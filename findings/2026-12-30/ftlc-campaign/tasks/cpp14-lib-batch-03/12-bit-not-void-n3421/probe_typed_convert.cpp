// probe: typed bit_not<int> must convert its argument to int (T) before applying ~
// standard: [bitwise.operations.not]/1  constexpr T operator()(const T& x) const;
#include <cstdio>
#include <functional>
int main() {
  std::printf("typed=%d\n", std::bit_not<int>{}(1.5));
  return 0;
}
