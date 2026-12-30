#include <regex>
#include <iostream>
int main() {
  std::regex re = std::regex("(\\d+)-(\\d+)", std::regex_constants::ECMAScript);
  std::smatch m;
  std::string s = "12-34";
  std::regex_match(s, m, re);
  std::cout << m[1] << " " << m[2] << "\n";
  return (m[1] == "12" && m[2] == "34") ? 0 : 1;
}
