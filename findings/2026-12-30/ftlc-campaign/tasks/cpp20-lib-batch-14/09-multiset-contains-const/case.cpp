#include <set>
#include <string>
#include <cstdio>
// [multiset] contains() const overload + transparent comparator (P0458R2)
struct cmp {
  using is_transparent = void;
  bool operator()(const std::string& a, const std::string& b) const { return a < b; }
  bool operator()(const std::string& a, const char* b) const { return a < b; }
  bool operator()(const char* a, const std::string& b) const { return a < b; }
};
int main() {
  std::multiset<std::string, cmp> m{"aa", "aa", "bb"};
  const std::multiset<std::string, cmp>& cm = m;
  std::printf("%d%d %d%d %d\n",
              (int)m.contains("aa"), (int)m.contains("cc"),
              (int)cm.contains("bb"), (int)cm.contains("zz"),
              (int)(m.count("aa") == 2));
  return 0;
}
