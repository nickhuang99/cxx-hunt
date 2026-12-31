#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::string s = "a1 b2 c3";
  std::regex re("[a-z]([0-9])");
  int n = 0;
  for (std::sregex_iterator it(s.begin(), s.end(), re), end; it != end; ++it) ++n;
  std::printf("n=%d\n", n);
}
