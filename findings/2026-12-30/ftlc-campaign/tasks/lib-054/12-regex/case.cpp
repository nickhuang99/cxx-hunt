#include <regex>
#include <string>
#include <iostream>
int main() {
  std::regex re("[0-9]+");
  std::smatch m;
  std::string s = "abc123def";
  bool found = std::regex_search(s, m, re);
  std::cout << found << " " << m.str() << "\n";
  return (found && m.str() == "123") ? 0 : 1;
}
