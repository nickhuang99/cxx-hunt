#include <print>
#include <cstdio>
// P3107R5/P3235R3: permit an efficient implementation of std::print (FILE* overloads + vprint_nonunicode)
int main() {
  std::print(stdout, "p {} {}\n", 1, "x");
  std::println(stderr, "e {}", 2);
  int v = 5;
  std::vprint_nonunicode(stdout, "v {}\n", std::make_format_args(v));
  std::print("plain {}\n", 3);
  return 0;
}
