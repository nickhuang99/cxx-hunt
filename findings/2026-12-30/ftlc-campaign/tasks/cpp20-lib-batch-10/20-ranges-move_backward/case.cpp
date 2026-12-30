// std::ranges::move_backward (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <string>
#include <memory>
#include <iostream>
struct Tracked {
  int v; bool moved = false;
  Tracked(int x) : v(x) {}
  Tracked(const Tracked&) = delete;
  Tracked& operator=(const Tracked&) = delete;
  Tracked(Tracked&& o) noexcept : v(o.v) { o.v = -1; o.moved = true; }
  Tracked& operator=(Tracked&& o) noexcept { v = o.v; o.v = -1; o.moved = true; return *this; }
};
int main() {
  // overlapping move to the right
  std::vector<int> a{1, 2, 3, 4, 5};
  auto r = std::ranges::move_backward(a.begin(), a.begin() + 3, a.end());
  std::cout << "ov=" << (r.in - a.begin()) << " " << (r.out - a.begin()) << " :";
  for (int x : a) std::cout << x; std::cout << "\n";
  // move-only types with unique_ptr
  std::vector<std::unique_ptr<int>> u; u.reserve(2);
  u.push_back(std::make_unique<int>(7)); u.push_back(std::make_unique<int>(8));
  std::vector<std::unique_ptr<int>> d(2);
  auto r2 = std::ranges::move_backward(u.begin(), u.end(), d.end());
  std::cout << "ptr=" << *d[0] << *d[1] << " null=" << (u[0] == nullptr) << " " << (r2.out - d.begin()) << "\n";
  // range overload (bidirectional required)
  std::vector<int> b{1, 2, 3, 4, 5};
  auto sr = std::ranges::subrange(b.begin(), b.begin() + 2);
  std::vector<int> c(5, 0);
  auto r3 = std::ranges::move_backward(sr, c.end());
  std::cout << "rng=" << (r3.out - c.begin()) << " :";
  for (int x : c) std::cout << x; std::cout << "\n";
  // empty
  std::vector<int> e, d2(2, 5);
  auto r4 = std::ranges::move_backward(e, d2.end());
  std::cout << "empty=" << (r4.out == d2.end()) << " " << d2[0] << "\n";
}
