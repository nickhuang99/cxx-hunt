// std::is_neq / is_gt / is_gteq (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
int main() {
  using S = std::strong_ordering; using P = std::partial_ordering;
  auto chk = [](bool a) { std::cout << a; };
  chk(std::is_neq(S::equal)); chk(std::is_gt(S::greater)); chk(std::is_gteq(S::equal)); std::cout << "\n";
  chk(std::is_neq(S::less)); chk(std::is_gt(S::less)); chk(std::is_gteq(S::less)); std::cout << "\n";
  // unordered: is_neq true, is_gt false, is_gteq false
  chk(std::is_neq(P::unordered)); chk(std::is_gt(P::unordered)); chk(std::is_gteq(P::unordered)); std::cout << "\n";
  int a = 3, b = 1;
  std::cout << ((a <=> b) > 0) << std::is_gt(a <=> b) << std::is_gteq(a <=> b) << std::is_neq(a <=> b) << "\n";
  return 0;
}
