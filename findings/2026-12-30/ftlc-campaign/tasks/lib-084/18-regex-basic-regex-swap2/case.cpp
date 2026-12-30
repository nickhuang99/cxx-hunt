// regex/basic regex/swap2 — std::swap(std::basic_regex) (C++11 [re.regex.swap]/[re.syn])
#include <regex>
#include <cstdio>
#include <utility>
int main(){
  std::regex a("ab*"), b("cd+");
  std::swap(a,b);
  std::printf("a=%d b=%d\n", (int)std::regex_match(std::string("cdd"), a), (int)std::regex_match(std::string("abb"), b));
  using std::swap; swap(a,b);
  std::printf("back=%d\n", (int)std::regex_match(std::string("abb"), a));
  return 0;
}
