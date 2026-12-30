// minimal repro: std::ranges::crend on an array evaluated before std::ranges::crbegin
// in the same TU -> ftlc then fails to resolve std::ranges::crbegin(const int[3]).
#include <ranges>
#include <cstdio>
int main() {
  int a[3] = {5, 6, 7};
  auto cre = std::ranges::crend(a);
  auto crb = std::ranges::crbegin(a);
  std::printf("%ld\n", (long)(cre - crb));
  return 0;
}
