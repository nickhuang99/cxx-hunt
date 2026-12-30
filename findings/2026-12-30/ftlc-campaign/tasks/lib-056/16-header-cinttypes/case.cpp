#include <cinttypes>
#include <cstdint>
#include <iostream>
int main() {
  int64_t v = 123;
  std::cout << (int)PRId64[0] << " " << (v == INT64_C(123)) << "\n";
  return v == INT64_C(123) ? 0 : 1;
}
