#include <set>
#include <string>
#include <string_view>
int main() {
  std::set<std::string> s{"ab"};
  // with default std::less<std::string> there is NO heterogeneous overload: passing a string_view
  // must be rejected (only less<> / transparent comparators enable it, [associative.reqmts])
  bool r = s.contains(std::string_view("ab"));
  (void)r;
  return 0;
}
