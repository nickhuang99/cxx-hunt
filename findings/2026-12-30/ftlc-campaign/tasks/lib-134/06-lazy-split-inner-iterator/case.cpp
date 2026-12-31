#include <ranges>
#include <string>
#include <cstdio>
int main(){
  std::string s = "xy z";
  auto ls = s | std::views::lazy_split(' ');
  auto outer = ls.begin();
  auto inner = (*outer).begin();
  std::printf("%c %c\n", *inner, *std::ranges::next(inner));
}
