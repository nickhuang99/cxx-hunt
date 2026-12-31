#include <regex>
#include <string>
#include <cstdio>
int main(){
  std::smatch m;
  std::string s = "abc";
  std::regex_search(s, m, std::regex("b"));
  auto a = m[0], b = m.prefix();
  a.swap(b);
  std::string x = a.str(), y = b.str();
  std::printf("x=[%s] y=[%s]\n", x.c_str(), y.c_str());
}
