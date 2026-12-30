// std::unordered_set::contains (C++20, [unord.req] / P0458R2)
// why: bool membership query for unordered_set; C++20 adds a heterogeneous overload
//      when Hash/KeyEqual are transparent.
#include <unordered_set>
#include <cstdio>
#include <string>

struct TransparentHash {
  using is_transparent = void;
  std::size_t operator()(std::string_view s) const noexcept { return std::hash<std::string_view>{}(s); }
};
struct TransparentEq {
  using is_transparent = void;
  bool operator()(std::string_view a, std::string_view b) const noexcept { return a == b; }
};

int main() {
  std::unordered_set<int> s{1, 2, 3, 5};
  std::printf("has1=%d has4=%d has5=%d size=%zu\n",
              s.contains(1), s.contains(4), s.contains(5), s.size());
  s.erase(3);
  std::printf("after_erase3 has3=%d\n", s.contains(3));
  s.insert(4);
  std::printf("after_insert4 has4=%d\n", s.contains(4));
  std::unordered_set<int> e;
  std::printf("empty=%d\n", e.contains(1));
  // string keys
  std::unordered_set<std::string> ss{"aa", "bb"};
  std::printf("str aa=%d cc=%d\n", ss.contains("aa"), ss.contains("cc"));
  // heterogeneous lookup with transparent hash/eq: const char* / string_view key
  std::unordered_set<std::string, TransparentHash, TransparentEq> ts{"alpha", "beta"};
  std::printf("hetero alpha=%d gamma=%d\n", ts.contains("alpha"), ts.contains("gamma"));
  std::printf("hetero_sv=%d\n", ts.contains(std::string_view("beta")));
  return 0;
}
