#include <array>
#include <memory>
int main() {
  std::unique_ptr<int> p[1];
  p[0] = std::make_unique<int>(5);
  auto a = std::to_array(p);      // gcc/clang reject (static_assert is_constructible); ftlc accepts
  (void)a;
  return 0;
}
