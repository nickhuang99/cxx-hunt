// std::ranges::move / move_result {in, out} (P0896R4) — -std=c++20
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
  // overlapping move to the left
  std::vector<int> a{1, 2, 3, 4, 5};
  auto r = std::ranges::move(a.begin() + 2, a.end(), a.begin());
  std::cout << "ov=" << (r.in - a.begin()) << " " << (r.out - a.begin()) << " :";
  for (int x : a) std::cout << x; std::cout << "\n";
  // move-only types
  std::vector<Tracked> src; src.reserve(3);
  src.emplace_back(10); src.emplace_back(20); src.emplace_back(30);
  std::vector<Tracked> dst; dst.reserve(3);
  dst.emplace_back(0); dst.emplace_back(0); dst.emplace_back(0);
  auto r2 = std::ranges::move(src, dst.begin());
  std::cout << "mo=" << dst[0].v << "," << dst[1].v << "," << dst[2].v
            << " src_moved=" << src[0].moved << " " << (r2.out - dst.begin()) << "\n";
  // range overload (rvalue range gives dangling? -> borrowed)
  std::vector<int> b{9, 8, 7}, c(3, 0);
  auto r3 = std::ranges::move(b, c.begin());
  std::cout << "rng=" << c[0] << c[1] << c[2] << " " << (r3.out - c.begin()) << "\n";
  // strings: moved-from usually empty
  std::vector<std::string> s1{"alpha", "beta"}, s2(2);
  std::ranges::move(s1, s2.begin());
  std::cout << "str=" << s2[0] << s2[1] << "\n";
  // empty
  std::vector<int> e, d(2, 5);
  auto r4 = std::ranges::move(e, d.begin());
  std::cout << "empty=" << (r4.out == d.begin()) << "\n";
}
