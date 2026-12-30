#include <regex>
#include <cstdio>
int main(){ std::string s = "abc123";
  printf("%d %d\n", (int)std::regex_match(s, std::regex("[a-z]+[0-9]+")),
    (int)std::regex_search(s, std::regex("[0-9]+"))); }
