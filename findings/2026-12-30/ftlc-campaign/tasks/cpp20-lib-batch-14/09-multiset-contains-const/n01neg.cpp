#include <set>
#include <string>
#include <string_view>
struct cmp {  // NOT transparent: only the key_type overload exists
  bool operator()(const std::string& a, const std::string& b) const { return a < b; }
};
int main() {
  std::multiset<std::string, cmp> s{"aa", "aa"};
  // no heterogeneous overload -> string_view cannot bind (no implicit conversion to std::string)
  bool r = s.contains(std::string_view("aa"));
  (void)r;
  return 0;
}
