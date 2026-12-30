#include <string>
#include <ranges>
#include <array>
#include <cstdio>
constexpr bool ctest(){
  std::string s = "zzz";
  std::array<char,3> a{'a','b','c'};
  s.assign_range(a);
  return s == "abc" && s.size() == 3;
}
int main(){
  std::string s = "old-value";
  std::array<char,3> a{'a','b','c'};
  s.assign_range(a);
  std::printf("%s|%zu ", s.c_str(), s.size());
  // container-compatible-range: a subrange over another string (valid C++23, gcc=clang accept)
  std::string src = "0123456";
  s.assign_range(std::ranges::subrange(src.begin()+2, src.begin()+5));
  std::printf("%s|%zu ", s.c_str(), s.size());
  std::printf("%d\n", (int)ctest());
}
