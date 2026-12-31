#include <ranges>
int main() {
  int a[3] = {1, 2, 3};
  (void)std::ranges::rend(a);
  (void)std::ranges::rbegin(a);
  return 0;
}
