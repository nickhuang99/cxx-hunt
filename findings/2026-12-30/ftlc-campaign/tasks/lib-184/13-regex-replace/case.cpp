#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::string s = "a1b1";
  std::string r = std::regex_replace(s, std::regex("1"), "X");
  std::printf("%s\n", r.c_str());
}
