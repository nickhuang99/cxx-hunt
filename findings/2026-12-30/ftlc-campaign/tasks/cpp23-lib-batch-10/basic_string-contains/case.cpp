#include <string>
#include <string_view>
#include <cstdio>
constexpr bool ctest(){
  std::string s = "hello world";
  return s.contains('o') && s.contains(std::string_view("lo w")) && s.contains("world")
      && !s.contains('z') && s.contains(std::string_view(""));
}
int main(){
  std::string s = "hello world";
  std::printf("%d%d%d%d ", (int)s.contains('h'), (int)s.contains('d'), (int)s.contains('z'),
              (int)s.contains(std::string_view("lo w")));
  std::printf("%d%d%d ", (int)s.contains("hello"), (int)s.contains(""), (int)s.contains(std::string_view("")));
  std::string empty;
  std::printf("%d%d ", (int)empty.contains(std::string_view("")), (int)empty.contains('a'));
  std::printf("%d\n", (int)ctest());
}
