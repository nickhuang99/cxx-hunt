#include <regex>
#include <cstdio>
int main(){
  std::regex ecma("a+", std::regex::ECMAScript);
  std::smatch m; std::string s = "aaa";
  bool ok = std::regex_match(s, m, ecma);
  int flags = (int)(ecma.flags() & std::regex::ECMAScript);
  std::regex deflt("a+");
  int df = (int)(deflt.flags() & std::regex::ECMAScript);
  std::printf("match=%d ecma=%d def_ecma=%d\n", (int)ok, flags, df);
}
