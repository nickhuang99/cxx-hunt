#include <string>
#include <string_view>
#include <cstdio>
constexpr bool ctest(){
  std::string s = "hello";
  return s.ends_with('o') && s.ends_with(std::string_view("lo")) && s.ends_with("llo")
      && s.ends_with(std::string_view("")) && !s.ends_with("hello world");
}
int main(){
  std::string s = "file.tar.gz";
  std::printf("%d%d%d ", (int)s.ends_with('z'), (int)s.ends_with(std::string_view("tar.gz")),
              (int)s.ends_with(".gz"));
  std::printf("%d%d ", (int)s.ends_with("z"), (int)s.ends_with("gz"));
  std::string short_s = "ab";
  std::printf("%d%d ", (int)short_s.ends_with("abc"), (int)short_s.ends_with(std::string_view("")));
  std::printf("%d\n", (int)ctest());
}
