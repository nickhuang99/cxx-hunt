#include <algorithm>
#include <string_view>
#include <vector>
#include <ranges>
#include <cstdio>
#include <cctype>
#include <array>
int main(){
  using std::string_view;
  string_view s="hello world";
  std::printf("ew=%d ew2=%d empty=%d long=%d\n",
    (int)std::ranges::ends_with(s,std::string_view("world")),
    (int)std::ranges::ends_with(s,std::string_view("hello")),
    (int)std::ranges::ends_with(s,std::string_view("")),
    (int)std::ranges::ends_with(s,std::string_view("!!hello world")));
  std::vector<int> v{1,2,3,4};
  int p[]{3,4};
  std::printf("ints=%d\n",(int)std::ranges::ends_with(v,p));
  std::printf("pred=%d\n",(int)std::ranges::ends_with(s,std::string_view("WORLD"),[](char a,char b){return std::tolower(a)==std::tolower(b);}));
  constexpr bool ce=[](){ std::array<char,3> a{'a','b','c'}; std::array<char,2> b{'b','c'}; return std::ranges::ends_with(a,b); }();
  std::printf("constexpr=%d\n",(int)ce);
  return 0;
}
