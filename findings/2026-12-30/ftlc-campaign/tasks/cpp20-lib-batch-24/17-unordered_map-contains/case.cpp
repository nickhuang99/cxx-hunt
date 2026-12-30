// std::unordered_map::contains (C++20, [unord.req] / P0458R2)
// why: bool membership test avoiding the find()!=end() dance, and a heterogeneous
//      overload for transparent Hash/KeyEqual.
#include <unordered_map>
#include <cstdio>
#include <string>
#include <string_view>

struct TransparentHash {
  using is_transparent = void;
  std::size_t operator()(std::string_view s) const noexcept { return std::hash<std::string_view>{}(s); }
};
struct TransparentEq {
  using is_transparent = void;
  bool operator()(std::string_view a, std::string_view b) const noexcept { return a == b; }
};

int main() {
  std::unordered_map<int, std::string> m{{1, "one"}, {2, "two"}, {3, "three"}};
  std::printf("has1=%d has2=%d has9=%d size=%zu\n",
              m.contains(1), m.contains(2), m.contains(9), m.size());
  m.erase(2);
  std::printf("after_erase2 has2=%d\n", m.contains(2));
  m[9] = "nine";
  std::printf("after_insert9 has9=%d\n", m.contains(9));
  m.at(1) = "ONE";
  std::printf("value=%s\n", m.at(1).c_str());
  std::unordered_map<int, int> e;
  std::printf("empty=%d\n", e.contains(0));
  // heterogeneous lookup
  std::unordered_map<std::string, int, TransparentHash, TransparentEq> tm{{"alpha", 1}, {"beta", 2}};
  std::printf("hetero alpha=%d gamma=%d sv_beta=%d\n",
              tm.contains("alpha"), tm.contains("gamma"), tm.contains(std::string_view("beta")));
  // rehash keeps membership
  tm.rehash(128);
  std::printf("after_rehash alpha=%d\n", tm.contains("alpha"));
  return 0;
}
