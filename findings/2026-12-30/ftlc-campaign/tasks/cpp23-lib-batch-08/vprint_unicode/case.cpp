#include <print>
#include <cstdio>
#include <string>
#include <string_view>
int main(){
  int x = 7; double d = 2.5; std::string s = "s";
  auto a1 = std::make_format_args(x, d);
  std::vprint_unicode(stdout, "u {} {:.1f}\n", a1);
  auto a2 = std::make_format_args(x);
  std::vprint_unicode_buffered(stdout, "ub {}\n", a2);
  auto a3 = std::make_format_args(s);
  std::vprint_unicode_buffered(std::string_view("ub2 {}\n"), a3);
  std::fflush(stdout);
}
