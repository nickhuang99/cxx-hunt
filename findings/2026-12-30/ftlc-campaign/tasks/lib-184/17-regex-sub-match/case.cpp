#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::smatch m; std::string s = "abc";
  std::regex_search(s, m, std::regex("b"));
  auto& sm = m[0];
  std::printf("matched=%d len=%d c=%c\n", (int)sm.matched, (int)(sm.second - sm.first), *sm.first);
}
