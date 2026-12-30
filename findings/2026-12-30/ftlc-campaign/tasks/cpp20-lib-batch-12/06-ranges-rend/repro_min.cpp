// minimal repro: std::ranges::rend on an array evaluated before std::ranges::rbegin
// in the same TU -> ftlc then fails to resolve std::ranges::rbegin(int[3]).
#include <ranges>
int main() {
  int a[3] = {1, 2, 3};
  (void)std::ranges::rend(a);
  (void)std::ranges::rbegin(a);
  return 0;
}
