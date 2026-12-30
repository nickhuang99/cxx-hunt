#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s = "a";
  s.append(2, 'b');                       // (1) count, ch
  std::printf("%s ", s.c_str());
  s.append("cd", 1);                      // (2) ptr, count
  std::printf("%s ", s.c_str());
  s.append("ef");                         // (3) ptr
  std::printf("%s ", s.c_str());
  s.append(std::string_view("ghij"), 1, 2);// (5) SV, pos, count
  std::printf("%s ", s.c_str());
  std::string t = "kl";
  s.append(t);                            // (6) string
  std::printf("%s ", s.c_str());
  s.append(t, 1, 1);                      // string, pos, count
  std::printf("%s ", s.c_str());
  s.append(s);                            // self-append must be safe
  std::printf("%s|%zu\n", s.c_str(), s.size());
}
