#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "x=1,y=2";
  std::regex re("([a-z])=([0-9])");
  std::sregex_token_iterator it(s.begin(), s.end(), re, 1), end;
  std::string out;
  for (; it != end; ++it) out += it->str();
  std::cout << out << "\n";
  return out == "xy" ? 0 : 1;
}
