// std::ranges::search_n (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
struct S { int k; };
int main() {
  std::vector<int> v{1, 2, 2, 2, 3};
  auto r = std::ranges::search_n(v, 3, 2);
  std::cout << "found=" << (r.begin() - v.begin()) << " len=" << std::ranges::distance(r) << "\n";
  // not found -> {last, last}
  auto r2 = std::ranges::search_n(v, 2, 3);
  std::cout << "none=" << (r2.begin() == v.end()) << "\n";
  // count == 0 -> {first, first}  (cppreference: if count <= 0, returns subrange{first, first})
  auto r3 = std::ranges::search_n(v, 0, 2);
  std::cout << "zero=" << (r3.begin() == v.begin()) << (r3.end() == v.begin()) << "\n";
  // predicate + projection
  std::vector<S> sv{{1}, {2}, {2}, {3}};
  auto r4 = std::ranges::search_n(sv, 2, 2, std::ranges::equal_to{}, &S::k);
  std::cout << "proj=" << (r4.begin() - sv.begin()) << "\n";
  // custom predicate: greater than 1
  auto r5 = std::ranges::search_n(v, 2, 1, std::ranges::greater{});
  std::cout << "pred=" << (r5.begin() - v.begin()) << "\n";
  // iterator/sentinel overload
  auto r6 = std::ranges::search_n(v.begin(), v.end(), 1, 2);
  std::cout << "is=" << (r6.begin() - v.begin()) << "\n";
  // empty range
  std::vector<int> e;
  std::cout << "empty=" << (std::ranges::search_n(e, 1, 1).begin() == e.end()) << "\n";
}
