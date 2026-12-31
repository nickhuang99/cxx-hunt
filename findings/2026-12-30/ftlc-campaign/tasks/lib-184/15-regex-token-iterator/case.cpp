#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::string s = "a,b,c";
  std::regex re(",");
  int n = 0;
  for (std::sregex_token_iterator it(s.begin(), s.end(), re, -1), end; it != end; ++it) ++n;
  std::printf("n=%d\n", n);
}
