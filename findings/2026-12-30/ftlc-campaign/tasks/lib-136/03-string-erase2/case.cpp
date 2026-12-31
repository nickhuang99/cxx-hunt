#include <string>
#include <cstdio>
int main(){
  std::string s = "abacada";
  std::erase(s, 'a');
  std::string t = "xyz123";
  std::erase_if(t, [](char c){ return c >= '0' && c <= '9'; });
  std::printf("%s %s\n", s.c_str(), t.c_str());
}
