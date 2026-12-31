#include <regex>
#include <cstdio>
int main(){
  std::regex a("a+"), b("b+");
  std::swap(a, b);
  std::printf("%d %d\n", (int)std::regex_match(std::string("bb"), a), (int)std::regex_match(std::string("aa"), b));
}
