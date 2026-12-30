// std::map::contains (C++20, [map.access] / P0458R2)
// why: bool membership test for std::map; C++20 also brings a heterogeneous
//      overload for transparent comparators.
#include <map>
#include <cstdio>
#include <string>

int main() {
  std::map<int, std::string> m{{1, "one"}, {2, "two"}, {3, "three"}};
  std::printf("has1=%d has2=%d has9=%d\n", m.contains(1), m.contains(2), m.contains(9));
  m.erase(2);
  std::printf("after_erase2 has2=%d size=%zu\n", m.contains(2), m.size());
  m[4] = "four";
  std::printf("after_insert4 has4=%d\n", m.contains(4));
  std::map<int, int> e;
  std::printf("empty=%d\n", e.contains(0));

  // heterogeneous lookup (no std::string temporary) with std::less<>
  std::map<std::string, int, std::less<>> sm{{"alpha", 1}, {"beta", 2}};
  std::printf("hetero alpha=%d beta=%d gamma=%d\n",
              sm.contains("alpha"), sm.contains("beta"), sm.contains("gamma"));
  const auto& csm = sm;
  std::printf("const beta=%d\n", csm.contains("beta"));
  // map operator[] on a value type, then contains
  sm["gamma"] = 3;
  std::printf("gamma=%d size=%zu\n", sm.contains("gamma"), sm.size());
  return 0;
}
