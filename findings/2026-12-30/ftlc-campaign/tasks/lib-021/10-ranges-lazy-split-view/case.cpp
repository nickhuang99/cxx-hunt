#include <ranges>
#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s = "a,bb,,c";
  auto sp = std::views::lazy_split(s, ',');
  int pieces = 0, chars = 0;
  for (auto p : sp) { ++pieces; chars += (int)std::ranges::distance(p); }
  std::printf("%d %d %d\n", pieces, chars, (int)sp.base().size());
  std::string t = "x--y--z";
  std::string_view pat = "--";
  auto sp2 = std::views::lazy_split(t, pat);
  int p2 = 0; for (auto q : sp2) ++p2;
  std::printf("%d\n", p2);
}
