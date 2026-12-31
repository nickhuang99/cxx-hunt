#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::smatch m;
  std::string s = "abc";
  std::regex_search(s, m, std::regex("b"));
  std::printf("%d %d %d\n", (int)(m[0] == "b"), (int)(m[0] != "c"), (int)(m[0] == std::string("b")));
}
