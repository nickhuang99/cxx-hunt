#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
#include <type_traits>
#include <concepts>
#include <iterator>

int main() {
  std::vector<std::string> v{"ab", "cd"};
  auto jw = v | std::views::join_with('-');
  auto cjw = v | std::views::join_with('-');
  using S  = std::ranges::sentinel_t<decltype(jw)>;
  using CS = std::ranges::sentinel_t<decltype(cjw)>;
  std::printf("S_dflt=%d CS_dflt=%d same_type=%d\n",
              (int)std::default_initializable<S>, (int)std::default_initializable<CS>,
              (int)std::same_as<S, CS>);
  S s{};
  CS cs = s;
  std::printf("begin_eq_constsent=%d\n", (int)(jw.begin() == cs));
  auto se = jw.end();
  int n = 0;
  for (auto i = jw.begin(); i != se; ++i) ++n;
  std::printf("scan=%d at_end=%d\n", n, (int)(jw.begin() == se));
  // const V join_with -> const sentinel, still a common range for a common outer
  const auto& cv = v;
  auto rj = cv | std::views::join_with('-');
  int cn = 0;
  for (auto i = rj.begin(); i != rj.end(); ++i) ++cn;
  std::printf("const_scan=%d\n", cn);
  // sentinel<!Const> -> sentinel<Const>  [range.join.with.sentinel] ctor (2)
  std::ranges::const_sentinel_t<decltype(jw)> cs2 = jw.end();
  std::printf("cs2_eq=%d\n", (int)(jw.begin() == cs2));
}
