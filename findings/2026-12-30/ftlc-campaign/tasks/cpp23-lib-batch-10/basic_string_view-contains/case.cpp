#include <string_view>
#include <cstdio>
constexpr bool ctest(){
  std::string_view v = "hello";
  return v.contains('e') && v.contains(std::string_view("ell")) && v.contains("hello") && v.contains("");
}
int main(){
  std::string_view v = "hello";
  std::printf("%d%d%d%d ", (int)v.contains('h'), (int)v.contains('o'), (int)v.contains('z'),
              (int)v.contains(std::string_view("el")));
  std::string_view e = "";
  std::printf("%d%d%d ", (int)e.contains(std::string_view("")), (int)e.contains('a'), (int)e.contains(""));
  std::string_view l = "abc";
  std::printf("%d%d ", (int)l.contains("abcd"), (int)l.contains("bc"));
  std::printf("%d\n", (int)ctest());
}
