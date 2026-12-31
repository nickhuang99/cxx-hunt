#include <string>
#include <cstdio>
int main(){
  std::string s = "abc";
  std::string r;
  for (auto it = s.begin(); it != s.end(); ++it) r.insert(r.end(), *it);
  std::printf("%s %c\n", r.c_str(), *s.begin());
}
