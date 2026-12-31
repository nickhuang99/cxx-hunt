#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::smatch m; std::string s = "icat";
  bool ok = std::regex_search(s, m, std::regex("cat"));
  std::printf("%d pos=%zu grp=%s\n", (int)ok, (size_t)m.position(), m[0].str().c_str());
}
