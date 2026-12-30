#include <array>
int main() {
  // different element types -> different array types: cross comparison must be rejected
  std::array<int, 2> a{1, 2};
  std::array<long, 2> b{1L, 2L};
  bool r = (a < b);
  (void)r;
  return 0;
}
