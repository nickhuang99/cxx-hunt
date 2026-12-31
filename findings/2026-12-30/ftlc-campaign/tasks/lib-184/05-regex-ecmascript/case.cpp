#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::smatch m; std::string s = "abab";
  bool ok = std::regex_search(s, m, std::regex("(ab)\\1"));
  std::printf("ok=%d g1=%s\n", (int)ok, ok ? m[1].str().c_str() : "-");
}
