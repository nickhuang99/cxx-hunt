#include <set>
#include <string_view>
int main() {
  std::multiset<std::string> m{"ab", "ab"};
  // default less<string>: no heterogeneous overload -> string_view must not bind
  bool r = m.contains(std::string_view("ab"));
  (void)r;
  return 0;
}
