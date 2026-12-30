#include <set>
#include <string>
#include <cstdio>
#include <type_traits>
// [associative.reqmts] contains(k) - P0458R2 "Checking for existence in std::map"
int main() {
  std::set<std::string> s{"alpha", "beta", "gamma"};
  const std::set<std::string>& cs = s;
  bool p = s.contains("beta"), q = s.contains("zeta");
  bool cp = cs.contains("alpha"), cq = cs.contains("zeta");
  std::set<int> e;                       // boundary: empty set
  bool e1 = e.contains(0);
  std::set<std::string, std::less<>> st{"aa", "bb"};   // transparent comparator -> hetero lookup
  bool t1 = st.contains("aa"), t2 = st.contains("cc");
  std::set<int> si{1, 2, 3};
  static_assert(std::is_same_v<decltype(s.contains("x")), bool>, "contains returns bool");
  std::printf("%d%d%d%d %d\n", (int)p, (int)q, (int)cp, (int)cq, (int)e1);
  std::printf("%d%d %d\n", (int)t1, (int)t2, (int)si.contains(4));
  std::printf("%d %d\n", (int)si.contains(1), (int)(s.size() == 3));
  return 0;
}
