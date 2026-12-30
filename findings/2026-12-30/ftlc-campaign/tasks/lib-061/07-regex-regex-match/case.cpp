#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "foo bar";
  bool a = std::regex_match(s, std::regex("foo bar"));
  bool b = std::regex_match(s, std::regex("foo"));
  std::cout << a << b << "\n";
  return (a && !b) ? 0 : 1;
}
