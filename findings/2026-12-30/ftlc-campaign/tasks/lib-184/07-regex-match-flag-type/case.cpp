#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::smatch m; std::string s = "abc";
  bool ok = std::regex_search(s, m, std::regex("^b"), std::regex_constants::match_not_bol);
  std::printf("ok=%d\n", (int)ok);
}
