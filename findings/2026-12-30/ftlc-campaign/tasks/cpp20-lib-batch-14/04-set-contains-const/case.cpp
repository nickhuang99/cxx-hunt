#include <set>
#include <string>
#include <cstdio>
// [associative.reqmts] contains() const overload + transparent lookup (P0458R2)
struct cmp {
  using is_transparent = void;
  bool operator()(const std::string& a, const std::string& b) const { return a < b; }
  bool operator()(const std::string& a, const std::string* b) const { return a < *b; }
  bool operator()(const std::string* a, const std::string& b) const { return *a < b; }
};
int main() {
  std::set<std::string, cmp> s{"aa", "aa", "bb"};   // set: duplicates collapse
  const std::set<int, std::less<>> ci{10, 20};
  std::printf("%d%d %d%d %d\n",
              (int)s.contains("aa"), (int)s.contains("cc"),
              (int)ci.contains(10), (int)ci.contains(30),
              (int)(s.count("aa") == 1));
  return 0;
}
