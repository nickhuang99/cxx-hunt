#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "cat dog";
  std::string r = std::regex_replace(s, std::regex("([a-z]+)"), "[$1]");
  std::cout << r << "\n";
  return r == "[cat] [dog]" ? 0 : 1;
}
