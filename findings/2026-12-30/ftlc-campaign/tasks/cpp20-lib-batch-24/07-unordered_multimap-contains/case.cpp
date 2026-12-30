// std::unordered_multimap::contains (C++20, [unord.req] / P0458R2)
// why: bool membership query on unordered_multimap, independent of the number of
//      equivalent keys.
#include <unordered_map>
#include <cstdio>
#include <string>

int main() {
  std::unordered_multimap<int, char> mm{{1, 'a'}, {1, 'b'}, {2, 'c'}, {3, 'd'}};
  std::printf("has1=%d has2=%d has9=%d size=%zu count1=%zu\n",
              mm.contains(1), mm.contains(2), mm.contains(9), mm.size(), mm.count(1));
  mm.erase(mm.find(1));
  std::printf("after_one_erase has1=%d count1=%zu\n", mm.contains(1), mm.count(1));
  mm.erase(1);
  std::printf("after_all_erase has1=%d\n", mm.contains(1));

  std::unordered_multimap<int, char> e;
  std::printf("empty=%d\n", e.contains(0));

  // string keys
  std::unordered_multimap<std::string, int> sm{{"x", 1}, {"x", 2}, {"y", 3}};
  std::printf("str x=%d y=%d z=%d\n", sm.contains("x"), sm.contains("y"), sm.contains("z"));
  const auto& csm = sm;
  std::printf("const_z=%d\n", csm.contains("z"));
  sm.emplace("z", 4);
  std::printf("after_emplace z=%d\n", sm.contains("z"));
  return 0;
}
