#include <regex>
#include <cstdio>
int main(){
  std::regex r("ab+c", std::regex::ECMAScript);
  std::printf("match=%d icase=%d\n", (int)std::regex_match(std::string("abbbc"), r),
              (int)r.flags() == (int)std::regex::ECMAScript ? 1 : 0);
  std::regex ri("ABC", std::regex::icase | std::regex::ECMAScript);
  std::printf("imatch=%d\n", (int)std::regex_match(std::string("abc"), ri));
}
