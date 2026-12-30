#include <format>
#include <string>
#include <cstdio>
int main(){
  std::string s = std::format("{}-{:.2f}-{:04d}", "x", 3.14159, 7);
  std::printf("%s\n", s.c_str());
  std::string t = std::format("{1}{0}{1}", 'a', "bc");
  std::printf("%s\n", t.c_str());
  std::string fmt = "{0} {1}";
  int one = 1;
  try {
    std::string bad = std::vformat(fmt, std::make_format_args(one));
    std::printf("nothrow\n");
  } catch (const std::format_error&) {
    std::printf("format_error\n");
  }
  char buf[8];
  auto r = std::format_to_n(buf, 4, "{}", 123456);
  std::printf("%d %ld\n", (int)r.size, (long)(r.out - buf));
}
