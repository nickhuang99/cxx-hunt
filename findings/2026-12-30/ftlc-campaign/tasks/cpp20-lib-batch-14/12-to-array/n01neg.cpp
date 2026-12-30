#include <array>
#include <memory>
int main() {
  // lvalue overload (1) requires is_constructible_v<T, T&>: a move-only element is rejected
  std::unique_ptr<int> p[1];
  p[0] = std::make_unique<int>(5);
  auto a = std::to_array(p);
  (void)a;
  return 0;
}
