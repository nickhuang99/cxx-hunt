#include <regex>
#include <cstdio>
int main(){ std::string s = "abc";
  std::cmatch m; std::regex_search("xabcy", m, std::regex("(a)(b)"));
  std::csub_match a = m[1], b = m[2];
  std::string s1 = a, s2 = b;
  a.swap(b);
  printf("[%s][%s] %d %d\n", s1.c_str(), s2.c_str(), (int)(a == s2), (int)(b == s1)); }
