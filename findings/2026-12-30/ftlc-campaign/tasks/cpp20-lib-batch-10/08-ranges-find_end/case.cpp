// std::ranges::find_end (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
struct S { int k; };
int main() {
  std::vector<int> h{1, 2, 1, 2, 1, 2}, n{1, 2};
  auto r = std::ranges::find_end(h, n);
  std::cout << "last=" << (r.begin() - h.begin()) << " len=" << std::ranges::distance(r) << "\n";
  // no match -> {last1, last1}
  std::vector<int> n2{9, 9};
  auto r2 = std::ranges::find_end(h, n2);
  std::cout << "none=" << (r2.begin() == h.end()) << (r2.end() == h.end()) << "\n";
  // empty needle -> {last1, last1} per cppreference for ranges::find_end
  std::vector<int> en;
  auto r3 = std::ranges::find_end(h, en);
  std::cout << "empty=" << (r3.begin() == h.end()) << "\n";
  // needle longer than haystack
  std::vector<int> big{1, 2, 1, 2, 1, 2, 1, 2};
  auto r4 = std::ranges::find_end(h, big);
  std::cout << "longer=" << (r4.begin() == h.end()) << "\n";
  // iterator/sentinel overload with projections
  std::vector<S> hs{{1}, {2}, {1}, {2}};
  std::vector<S> ns{{1}, {2}};
  auto r5 = std::ranges::find_end(hs.begin(), hs.end(), ns.begin(), ns.end(), {}, &S::k, &S::k);
  std::cout << "proj=" << (r5.begin() - hs.begin()) << "\n";
  // predicate
  auto r6 = std::ranges::find_end(h.begin(), h.end(), n.begin(), n.end(),
                                  [](int x, int y) { return x == y; });
  std::cout << "pred=" << (r6.begin() - h.begin()) << "\n";
}
