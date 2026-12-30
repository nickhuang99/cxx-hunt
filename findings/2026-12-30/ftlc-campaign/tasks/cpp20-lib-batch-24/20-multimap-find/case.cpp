// std::multimap::find (C++20 context, [multimap.lookup] / P0146R1? heterogeneous find C++14)
// why: multimap allows equivalent keys, so find() returns ANY one of the equivalent
//      elements (use equal_range for all); the C++14 heterogeneous overload (K)
//      participates when Compare::is_transparent is valid.
#include <map>
#include <cstdio>
#include <string>
#include <string_view>

int main() {
  std::multimap<int, char> mm{{1, 'a'}, {2, 'b'}, {1, 'c'}, {1, 'd'}, {3, 'e'}};
  auto it = mm.find(1);
  bool in_range = it != mm.end() && it->first == 1;
  auto er = mm.equal_range(1);
  long n_eq = std::distance(er.first, er.second);
  std::printf("found=%d in_range=%d val_is_one_of=%d\n", it != mm.end(), in_range,
              (it->second == 'a' || it->second == 'c' || it->second == 'd'));
  // the found key must have count()/equal_range() size 3, and the key must be the min of them
  std::printf("eq_count=%ld count=%zu\n", n_eq, mm.count(1));
  // missing key -> end()
  std::printf("missing=%d\n", mm.find(99) == mm.end());
  // const overload returns const_iterator
  const auto& cmm = mm;
  auto cit = cmm.find(2);
  std::printf("const_find=%d val=%c is_const_iter=%d\n", cit != cmm.end(), cit->second,
              (int)std::is_same_v<decltype(cit), std::multimap<int, char>::const_iterator>);
  // empty multimap
  std::multimap<int, char> e;
  std::printf("empty=%d\n", e.find(1) == e.end());
  // heterogeneous find with transparent comparator (string key, const char* / string_view)
  std::multimap<std::string, int, std::less<>> sm{{"aa", 1}, {"aa", 2}, {"bb", 3}};
  auto hit = sm.find(std::string_view("aa"));
  std::printf("hetero_a=%d a_count=%zu hetero_bb=%d missing=%d\n",
              hit != sm.end() && hit->first == "aa", sm.count("aa"),
              sm.find("bb") != sm.end(), sm.find("zz") == sm.end());
  // iterator range returned is consistent with equal_range
  std::printf("er_consistent=%d\n",
              std::distance(er.first, er.second) == (long)mm.count(1));
  return 0;
}
