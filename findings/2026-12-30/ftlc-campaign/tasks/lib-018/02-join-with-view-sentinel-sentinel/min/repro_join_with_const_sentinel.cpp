// probe: sentinel<!Const> -> sentinel<Const> ctor [range.join.with.sentinel] (2)
#include <ranges>
#include <forward_list>
#include <string>
#include <cstdio>
int main() {
  std::forward_list<std::string> fl{"ab", "cd"};
  auto jw = fl | std::views::join_with('-');
  std::ranges::const_sentinel_t<decltype(jw)> cs = jw.end();
  std::printf("begin_eq=%d\n", (int)(jw.begin() == cs));
}
