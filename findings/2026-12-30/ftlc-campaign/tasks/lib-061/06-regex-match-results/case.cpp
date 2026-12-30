#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "a1b2c3";
  std::regex re("[0-9]");
  std::sregex_token_iterator it(s.begin(), s.end(), re, -1), end;
  int n = 0; std::string joined;
  for (; it != end; ++it) { n++; joined += it->str(); }
  std::cout << n << " " << joined << "\n";
  return (n == 4 && joined == "abc") ? 0 : 1;
}
