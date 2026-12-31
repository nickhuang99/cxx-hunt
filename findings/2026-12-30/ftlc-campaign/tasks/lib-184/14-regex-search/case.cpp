#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::smatch m;
  std::string s = "xxfooyy";
  bool ok = std::regex_search(s, m, std::regex("foo"));
  std::printf("%d %zu %s\n", (int)ok, (size_t)m.position(), m[0].str().c_str());
}
