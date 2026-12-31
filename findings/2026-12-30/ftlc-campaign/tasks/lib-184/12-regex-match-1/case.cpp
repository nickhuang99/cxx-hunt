#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::smatch m;
  std::string s = "ab12";
  bool ok = std::regex_match(s, m, std::regex("([a-z]+)([0-9]+)"));
  std::printf("%d %s %s\n", (int)ok, m[1].str().c_str(), m[2].str().c_str());
}
