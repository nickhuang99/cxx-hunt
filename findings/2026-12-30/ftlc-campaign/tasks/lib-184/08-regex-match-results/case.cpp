#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::smatch m; std::string s = "abc";
  std::regex_search(s, m, std::regex("b"));
  std::printf("ready=%d size=%zu prefix=%s suffix=%s\n", (int)m.ready(), m.size(), m.prefix().str().c_str(), m.suffix().str().c_str());
}
