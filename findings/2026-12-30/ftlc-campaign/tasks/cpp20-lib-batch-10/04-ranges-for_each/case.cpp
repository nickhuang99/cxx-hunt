// std::ranges::for_each / for_each_result {in, fun} (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
struct Pt { std::string name; int n; };
int main() {
  std::vector<int> v{1, 2, 3};
  int sum = 0;
  auto r = std::ranges::for_each(v, [&](int x) { sum += x; });
  std::cout << "sum=" << sum << " in_end=" << (r.in == v.end()) << "\n";
  // fun is copied in and can hold state
  std::vector<Pt> p{{"a", 1}, {"b", 2}, {"c", 3}};
  auto r2 = std::ranges::for_each(p, [](int x) { return x * 2; }, &Pt::n);
  std::cout << "proj_ret=" << r2.fun(5) << " sz=" << (r2.in == p.end()) << "\n";
  // mutable modification through reference
  std::vector<int> w{1, 2, 3, 4};
  std::ranges::for_each(w, [](int& x) { x *= x; });
  std::cout << "sq="; for (int x : w) std::cout << x << ","; std::cout << "\n";
  // iterator/sentinel overload
  int cnt = 0;
  auto r3 = std::ranges::for_each(w.begin(), w.end(), [&](int) { ++cnt; });
  std::cout << "is=" << cnt << " end=" << (r3.in == w.end()) << "\n";
  // edge: empty range
  std::vector<int> e; bool called = false;
  auto r4 = std::ranges::for_each(e, [&](int) { called = true; });
  std::cout << "empty=" << called << " " << (r4.in == e.end()) << "\n";
  // edge: view (range overload on non-container)
  std::vector<int> res;
  std::ranges::for_each(std::views::iota(1, 6), [&](int x) { res.push_back(x); });
  std::cout << "iota=" << res.size() << res.back() << "\n";
}
