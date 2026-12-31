#include <ranges>
#include <string>
#include <vector>
#include <cstdio>
int main(){
  std::string s = "a-b-c";
  int n = 0;
  for (auto part : s | std::views::lazy_split('-')) {
    for (char c : part) std::printf("%c", c);
    ++n;
  }
  std::printf(" n=%d\n", n);
}
