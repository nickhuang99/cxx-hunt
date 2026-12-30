#include <string>
#include <cstdio>
constexpr bool ctest(){
  std::string s = "abcd";
  s.resize(2);
  bool ok = (s == "ab" && s.size() == 2);
  s.resize(4, 'z');
  return ok && s == "abzz";
}
int main(){
  std::string s = "hello";
  s.resize(2);
  std::printf("%s|%zu ", s.c_str(), s.size());
  s.resize(5, 'x');
  std::printf("%s ", s.c_str());
  s.resize(8);                                 // default CharT() == '\0'
  std::printf("%zu|%d ", s.size(), (int)s[7]);
  s.resize(0);
  std::printf("%zu|%d|%d\n", s.size(), (int)s.empty(), (int)ctest());
}
