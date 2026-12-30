// forward_list relational operators (C++20, [forward.list.nonmembers] / P1614R2)
// why: C++20 replaces the six relational operators with operator<=> (synth-three-way
//      on elements) plus operator==, so a non-<=> element type falls back to <.
#include <forward_list>
#include <cstdio>
#include <string>
#include <compare>

struct OnlyLt {
  int v;
  friend bool operator==(OnlyLt a, OnlyLt b) { return a.v == b.v; }
  friend bool operator<(OnlyLt a, OnlyLt b) { return a.v < b.v; }
};

int main() {
  std::forward_list<int> a{1, 2, 3}, b{1, 2, 3}, c{1, 2, 4}, d{1, 2};
  std::printf("eq=%d ne=%d\n", a == b, a != c);
  std::printf("lt=%d gt=%d le=%d ge=%d\n", a < c, c > a, a <= b, a >= c);
  // prefix ordering: shorter is smaller
  std::printf("prefix lt=%d gt=%d\n", d < a, a > d);
  // <=> exists for ints in C++20
  auto r = (a <=> c);
  std::printf("spaceship=%d eq=%d\n", (int)(r < 0), (int)(a <=> b == 0));
  // empty lists
  std::forward_list<int> e1, e2;
  std::printf("empty eq=%d lt=%d\n", e1 == e2, e1 < a);
  // element type with only < and == : synth-three-way falls back to <
  std::forward_list<OnlyLt> x{OnlyLt{1}, OnlyLt{5}}, y{OnlyLt{1}, OnlyLt{7}};
  std::printf("onlylt lt=%d eq=%d ge=%d\n", x < y, x == y, x >= y);
  std::printf("onlylt sp=%d\n", (int)((x <=> y) < 0));
  // string elements (std::string has <=> in C++20)
  std::forward_list<std::string> s1{"ab", "c"}, s2{"ab", "d"};
  std::printf("str lt=%d eq=%d\n", s1 < s2, s1 == s1);
  return 0;
}
