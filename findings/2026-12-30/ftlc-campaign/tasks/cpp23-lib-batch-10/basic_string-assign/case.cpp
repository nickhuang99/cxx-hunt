#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s;
  s.assign(3, 'a');                       // (1)
  std::printf("%s ", s.c_str());
  s.assign("hello", 3);                   // (2)
  std::printf("%s ", s.c_str());
  s.assign("world");                      // (3)
  std::printf("%s ", s.c_str());
  s.assign(std::string_view("abcdef"), 2, 3); // (4) SV, pos, count
  std::printf("%s ", s.c_str());
  std::string t = "tuvw";
  s.assign(t, 1, 2);                      // (6) string, pos, count
  std::printf("%s ", s.c_str());
  s.assign(t.begin(), t.begin()+2);       // range iterators
  std::printf("%s ", s.c_str());
  s.assign(s);                            // self-assign must be safe
  std::printf("%s|%zu\n", s.c_str(), s.size());
}
