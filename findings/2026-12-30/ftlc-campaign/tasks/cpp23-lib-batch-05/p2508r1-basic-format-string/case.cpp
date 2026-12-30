// P2508R1: std::basic_format_string is user-visible (aliases + format_args)
#include <format>
#include <cstdio>
#include <string>
int main(){
  std::format_string<int> fs = "{}";
  int x = 5;
  std::format_args fa = std::make_format_args(x);
  std::string rt = std::vformat("{0}-{0}", fa);
  printf("[%s] [%s]\n", std::format(fs, 5).c_str(), rt.c_str());
  static_assert(std::is_same_v<std::format_string<int>, std::basic_format_string<char, int>>);
}
