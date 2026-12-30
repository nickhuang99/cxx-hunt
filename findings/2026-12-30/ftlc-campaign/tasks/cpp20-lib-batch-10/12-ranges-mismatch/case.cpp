// std::ranges::mismatch / mismatch_result {in1, in2} (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
#include <string>
struct S { int k; };
int main() {
  std::vector<int> a{1, 2, 3, 4}, b{1, 2, 9, 4};
  auto r = std::ranges::mismatch(a, b);
  std::cout << "m=" << (r.in1 - a.begin()) << " " << (r.in2 - b.begin()) << "\n";
  // identical -> both ends
  auto r2 = std::ranges::mismatch(a, a);
  std::cout << "same=" << (r2.in1 == a.end()) << (r2.in2 == a.end()) << "\n";
  // different lengths (equal prefix): stops at shorter end
  std::vector<int> c{1, 2};
  auto r3 = std::ranges::mismatch(a, c);
  std::cout << "len=" << (r3.in1 - a.begin()) << " " << (r3.in2 == c.end()) << "\n";
  // predicate + projections
  std::vector<S> sa{{1}, {2}}, sb{{1}, {3}};
  auto r4 = std::ranges::mismatch(sa, sb, [](int x, int y) { return x == y; }, &S::k, &S::k);
  std::cout << "proj=" << (r4.in1 - sa.begin()) << " " << (r4.in2 - sb.begin()) << "\n";
  // case-insensitive predicate
  std::string s1 = "Abc", s2 = "aBd";
  auto r5 = std::ranges::mismatch(s1, s2, [](char x, char y) { return std::tolower(x) == std::tolower(y); });
  std::cout << "ci=" << (r5.in1 - s1.begin()) << "\n";
  // iterator/sentinel overloads with 3 vs 4 iterators
  auto r6 = std::ranges::mismatch(a.begin(), a.end(), b.begin(), b.end());
  auto r7 = std::ranges::mismatch(a.begin(), a.end(), b.begin(), b.end(), std::equal_to{});
  std::cout << "is=" << (r6.in1 - a.begin()) << " " << (r7.in1 - a.begin()) << "\n";
  // empty
  std::vector<int> z;
  auto r8 = std::ranges::mismatch(z, a);
  std::cout << "empty=" << (r8.in1 == z.end()) << " " << (r8.in2 == a.begin()) << "\n";
}
