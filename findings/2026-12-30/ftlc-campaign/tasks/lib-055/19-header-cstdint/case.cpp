#include <cstdint>
#include <iostream>
int main() {
  int8_t a = -1; uint64_t b = UINT64_MAX; intptr_t c = -2;
  std::cout << (int)a << " " << (b == ~0ull) << " " << (int)c << "\n";
  return ((int)a == -1 && b == ~0ull && (int)c == -2) ? 0 : 1;
}
