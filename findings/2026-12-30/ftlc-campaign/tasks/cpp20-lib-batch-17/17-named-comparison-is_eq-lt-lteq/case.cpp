// std::is_eq / is_lt / is_lteq (P0768R1) — -std=c++20
#include <compare>
#include <iostream>
int main() {
  using S = std::strong_ordering; using W = std::weak_ordering; using P = std::partial_ordering;
  auto chk = [](bool a, bool b, bool c) { std::cout << a << b << c; };
  chk(std::is_eq(S::equal), std::is_lt(S::less), std::is_lteq(S::equal)); std::cout << "\n";
  chk(std::is_eq(S::less), std::is_lt(S::greater), std::is_lteq(S::less)); std::cout << "\n";
  chk(std::is_eq(W::equivalent), std::is_lt(W::less), std::is_lteq(W::equivalent)); std::cout << "\n";
  chk(std::is_eq(P::equivalent), std::is_lt(P::less), std::is_lteq(P::greater)); std::cout << "\n";
  // unordered: none of is_eq/is_lt/is_lteq hold
  chk(std::is_eq(P::unordered), std::is_lt(P::unordered), std::is_lteq(P::unordered)); std::cout << "\n";
  // usable directly on a <=> expression
  int a = 1, b = 2;
  std::cout << ((a <=> b) < 0) << std::is_lt(a <=> b) << std::is_lteq(a <=> b) << std::is_eq(a <=> b) << "\n";
  return 0;
}
