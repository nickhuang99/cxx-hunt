// P2770R0 (LWG 3698): std::regex_iterator / regex_token_iterator are stashing iterators -> input_iterator
#include <regex>
#include <iterator>
#include <string>
#include <cstdio>
int main(){
  std::string s = "a1b22c333";
  std::regex re("[a-z][0-9]+");
  std::regex_iterator<std::string::const_iterator> it(s.begin(), s.end(), re), end;
  static_assert(std::input_iterator<decltype(it)>);
  static_assert(!std::forward_iterator<decltype(it)>);
  int n = 0; std::size_t total = 0;
  for (; it != end; ++it) { ++n; total += it->str().size(); }
  std::regex_token_iterator<std::string::const_iterator> t(s.begin(), s.end(), re), te;
  static_assert(std::input_iterator<decltype(t)>);
  static_assert(!std::forward_iterator<decltype(t)>);
  int m = 0; for (; t != te; ++t) ++m;
  printf("n=%d total=%zu m=%d\n", n, total, m);
}
