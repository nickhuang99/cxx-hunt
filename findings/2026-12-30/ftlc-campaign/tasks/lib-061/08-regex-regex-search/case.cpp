#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "xxx2024yyy";
  std::smatch m;
  bool a = std::regex_search(s, m, std::regex("[0-9]+"));
  bool b = std::regex_search(s, std::regex("zzz"));
  std::cout << a << b << " " << m.str() << "\n";
  return (a && !b && m.str() == "2024") ? 0 : 1;
}
