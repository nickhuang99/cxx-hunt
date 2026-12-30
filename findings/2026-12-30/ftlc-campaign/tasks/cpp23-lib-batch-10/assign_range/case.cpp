#include <string>
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::string s = "abc";
  // input-only range (filter view) is a container-compatible-range
  auto letters = std::views::iota('A','F') | std::views::filter([](char c){ return c != 'C'; });
  s.assign_range(letters);
  std::printf("%s|%zu ", s.c_str(), s.size());
  // subrange over a string: valid container-compatible-range
  std::string src = "0123456";
  s.assign_range(std::ranges::subrange(src.begin()+2, src.begin()+5));
  std::printf("%s ", s.c_str());
  std::vector<signed char> sv{'q','r'};
  s.assign_range(sv);
  std::printf("%s\n", s.c_str());
}
