#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::regex re("a(b+)c");
  std::smatch m;
  std::string s = "abbbc";
  bool ok = std::regex_match(s, m, re);
  std::printf("ok=%d grp=%s n=%d\n", (int)ok, ok ? m[1].str().c_str() : "-", (int)m.size());
}
