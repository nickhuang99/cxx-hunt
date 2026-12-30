#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s = "0123456789";
  s.replace(2, 3, "abc");                     // (pos,count,ptr)
  std::printf("%s ", s.c_str());
  s.replace(0, 2, 3, '#');                    // (pos,count,count2,ch)
  std::printf("%s ", s.c_str());
  s.replace(s.begin()+0, s.begin()+2, std::string("xx")); // (iter,iter,string)
  std::printf("%s ", s.c_str());
  std::string t = "ZZ";
  s.replace(1, 2, t, 1, 1);                   // (pos,count,string,pos2,count2)
  std::printf("%s ", s.c_str());
  s.replace(s.begin(), s.begin()+1, std::string_view("QQ")); // iter pair + SV-convertible
  std::printf("%s ", s.c_str());
  s.replace(0, 1, 1, 'P');                    // tail
  std::printf("%s|%zu\n", s.c_str(), s.size());
}
