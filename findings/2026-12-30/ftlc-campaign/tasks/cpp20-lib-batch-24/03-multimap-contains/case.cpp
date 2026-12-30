// std::multimap::contains (C++20, [associative.reqmts] / P0458R2)
// why: gives a bool answer for membership without constructing an iterator,
//      and (C++20) adds a heterogeneous overload when Compare::is_transparent.
#include <map>
#include <cstdio>
#include <string>

int main() {
  std::multimap<int, char> mm{{1, 'a'}, {2, 'b'}, {1, 'c'}, {3, 'd'}};
  std::printf("has1=%d has2=%d has9=%d\n", mm.contains(1), mm.contains(2), mm.contains(9));
  std::printf("size1=%zu size3=%zu\n", mm.count(1), mm.count(3));

  // equivalent keys: erasing one of the two leaves contains() still true
  mm.erase(mm.find(1));
  std::printf("after_erase_one has1=%d count1=%zu\n", mm.contains(1), mm.count(1));
  mm.erase(1);
  std::printf("after_erase_all has1=%d\n", mm.contains(1));

  // empty container
  std::multimap<int, char> e;
  std::printf("empty=%d\n", e.contains(0));

  // heterogeneous lookup with transparent comparator (no std::string temporary)
  std::multimap<std::string, int, std::less<>> sm{{"apple", 1}, {"banana", 2}, {"apple", 3}};
  std::printf("hetero_apple=%d banana=%d cherry=%d\n",
              sm.contains("apple"), sm.contains("banana"), sm.contains("cherry"));
  // const container still answers
  const auto& csm = sm;
  std::printf("const_has=%d\n", csm.contains("banana"));
  // insert then contains
  sm.insert({"cherry", 9});
  std::printf("after_insert cherry=%d size=%zu\n", sm.contains("cherry"), sm.size());
  return 0;
}
