// probe: join_with_view const iterator/sentinel construction [range.join.with.iterator] ctor (2),
//        [range.join.with.sentinel] ctor (2):  iterator<!Const> -> iterator<Const>, sentinel<!Const> -> sentinel<Const>
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main() {
  std::vector<std::string> v{"ab", "cd"};
  auto jw = v | std::views::join_with('-');
  std::ranges::const_iterator_t<decltype(jw)> cit = jw.begin();
  std::ranges::const_sentinel_t<decltype(jw)> cs = jw.end();
  std::printf("deref=%c eq=%d\n", *cit, (int)(cit == cs));
}
