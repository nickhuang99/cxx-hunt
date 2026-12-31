#include <regex>
#include <cctype>
#include <cstdio>
int main(){
  std::regex_traits<char> t;
  std::printf("len=%d eq=%d translate=%c\n", (int)t.length("abc"), (int)t.equivalent("a", "a"), t.translate('x'));
}
