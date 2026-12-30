#include <print>
#include <cstdio>
int main(){
  int x = 7;
  auto a = std::make_format_args(x);
  std::vprint_unicode_buffered(stdout, "{}\n", a);
  std::fflush(stdout);
}
