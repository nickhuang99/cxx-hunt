#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::smatch a, b; std::string s = "abc";
  std::regex_search(s, a, std::regex("b"));
  swap(a, b);
  std::printf("b_ready=%d b0=%s\n", (int)b.ready(), b[0].str().c_str());
}
