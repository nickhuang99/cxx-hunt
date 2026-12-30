#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "abc123";
  std::smatch m;
  std::regex_search(s, m, std::regex("([a-z]+)([0-9]+)"));
  std::cout << m.size() << " " << m.str(1) << " " << m.str(2) << " " << m[1].matched << "\n";
  return (m.size() == 3 && m.str(1) == "abc" && m.str(2) == "123") ? 0 : 1;
}
