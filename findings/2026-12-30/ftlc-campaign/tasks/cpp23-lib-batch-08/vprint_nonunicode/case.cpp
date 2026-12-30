#include <print>
#include <cstdio>
#include <string>
#include <string_view>
int main(){
  int x = 7; double d = 2.5; std::string s = "s";
  auto a1 = std::make_format_args(x, d);
  std::vprint_nonunicode(stdout, "n {} {:.1f}\n", a1);
  auto a2 = std::make_format_args(x);
  std::vprint_nonunicode_buffered(stdout, "nb {}\n", a2);
  auto a3 = std::make_format_args(s);
  std::vprint_nonunicode_buffered(std::string_view("nb2 {}\n"), a3);
  std::fflush(stdout);
}
