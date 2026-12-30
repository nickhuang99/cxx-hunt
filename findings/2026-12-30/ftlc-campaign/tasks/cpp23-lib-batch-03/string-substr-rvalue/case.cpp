// P2438R2 basic_string::substr() &&
#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::string s = "hello world";
  std::string a = std::move(s).substr(6);
  std::string t = "abcdef";
  std::string b = std::move(t).substr(1, 3);
  printf("a=[%s] b=[%s]\n", a.c_str(), b.c_str());
  std::string t2 = "abcdef";
  std::string c = t2.substr(2);   // lvalue path
  printf("c=[%s]\n", c.c_str());
  return 0;
}
