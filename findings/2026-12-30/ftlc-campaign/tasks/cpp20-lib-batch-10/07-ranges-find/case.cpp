// std::ranges::find / find_if / find_if_not (P0896R4) — -std=c++20
#include <algorithm>
#include <ranges>
#include <vector>
#include <iostream>
#include <string>
struct S { int id; std::string nm; };
int main() {
  std::vector<int> v{3, 1, 4, 1, 5};
  auto a = std::ranges::find(v, 4);
  auto b = std::ranges::find(v, 9);
  std::cout << "find=" << (a - v.begin()) << " nf=" << (b == v.end()) << "\n";
  // projection: find by field
  std::vector<S> sv{{1, "a"}, {2, "b"}, {3, "c"}};
  auto c = std::ranges::find(sv, 2, &S::id);
  std::cout << "proj=" << c->nm << "\n";
  auto d = std::ranges::find(sv, std::string("c"), &S::nm);
  std::cout << "projstr=" << d->id << "\n";
  // find_if / find_if_not with projection
  auto e = std::ranges::find_if(sv, [](int id) { return id > 1; }, &S::id);
  auto f = std::ranges::find_if_not(sv, [](int id) { return id < 3; }, &S::id);
  std::cout << "if=" << e->id << " ifnot=" << f->id << "\n";
  // empty range
  std::vector<int> z;
  std::cout << "empty=" << (std::ranges::find(z, 1) == z.end())
            << (std::ranges::find_if(z, [](int) { return true; }) == z.end()) << "\n";
  // subrange (non-container view) + iterator/sentinel overload
  auto sr = std::ranges::subrange(v.begin() + 1, v.begin() + 4);
  std::cout << "sub=" << (std::ranges::find(sr, 4) - v.begin()) << " "
            << (std::ranges::find_if_not(v.begin(), v.end(), [](int x) { return x < 3; }) - v.begin()) << "\n";
}
