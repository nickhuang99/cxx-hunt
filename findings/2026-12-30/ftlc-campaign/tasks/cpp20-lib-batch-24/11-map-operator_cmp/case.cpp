// map operator== and operator<=> (C++20, [map.nonmembers] / P1614R2)
// why: C++20 replaces map's six relational operators with operator<=> (synth-three-way
//      element comparison) plus operator== (vector of pairs lexicographic compare).
#include <map>
#include <cstdio>
#include <string>
#include <compare>

struct OnlyLt {             // synth-three-way fallback type (has < and == only)
  int v;
  friend bool operator==(OnlyLt a, OnlyLt b) { return a.v == b.v; }
  friend bool operator<(OnlyLt a, OnlyLt b) { return a.v < b.v; }
};

int main() {
  std::map<int, int> a{{1, 10}, {2, 20}}, b{{1, 10}, {2, 20}}, c{{1, 10}, {2, 30}}, d{{1, 10}};
  std::printf("eq=%d ne=%d lt=%d gt=%d\n", a == b, a != c, d < a, c > a);
  auto r1 = (a <=> c);
  std::printf("sp_key_lt=%d sp_eq=%d\n", (int)(r1 < 0), (int)((a <=> b) == 0));
  // value differs in mapped value, same keys -> c is greater than a
  std::printf("val_diff=%d\n", (int)((a <=> c) < 0));
  // prefix ordering (fewer pairs is smaller)
  std::printf("prefix=%d ge=%d\n", (int)((d <=> a) < 0), d >= a);
  // string keys
  std::map<std::string, int> s1{{"a", 1}, {"b", 2}}, s2{{"a", 1}, {"b", 3}};
  std::printf("str_lt=%d str_eq=%d\n", s1 < s2, s1 == s1);
  // mapped type with only < and == : synth-three-way fallback in <=>
  std::map<int, OnlyLt> m1{{1, {2}}}, m2{{1, {5}}};
  std::printf("onlylt_sp_lt=%d onlylt_eq=%d\n", (int)((m1 <=> m2) < 0), m1 == m2);
  return 0;
}
