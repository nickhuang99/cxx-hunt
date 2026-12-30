// std::ranges::search (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
struct S { int k; };
int main() {
  std::vector<int> h{1, 2, 3, 2, 3, 4}, n{2, 3};
  auto r = std::ranges::search(h, n);
  std::cout << "first=" << (r.begin() - h.begin()) << " len=" << std::ranges::distance(r) << "\n";
  // none -> {last1, last1}
  std::vector<int> n2{9};
  auto r2 = std::ranges::search(h, n2);
  std::cout << "none=" << (r2.begin() == h.end()) << (r2.end() == h.end()) << "\n";
  // empty needle -> {first1, first1}
  std::vector<int> e;
  auto r3 = std::ranges::search(h, e);
  std::cout << "empty=" << (r3.begin() == h.begin()) << (r3.end() == h.begin()) << "\n";
  // needle longer than haystack
  std::vector<int> big{1, 2, 3, 2, 3, 4, 5, 6};
  std::cout << "longer=" << (std::ranges::search(h, big).begin() == h.end()) << "\n";
  // projections + predicate
  std::vector<S> hs{{1}, {2}, {3}}, ns{{2}, {3}};
  auto r4 = std::ranges::search(hs, ns, {}, &S::k, &S::k);
  std::cout << "proj=" << (r4.begin() - hs.begin()) << "\n";
  // iterator/sentinel overload with predicate
  auto r5 = std::ranges::search(h.begin(), h.end(), n.begin(), n.end(),
                                [](int x, int y) { return x == y; });
  std::cout << "pred=" << (r5.begin() - h.begin()) << "\n";
  // borrowed_subrange_t check
  static_assert(std::same_as<decltype(r), std::ranges::dangling> == false);
}
