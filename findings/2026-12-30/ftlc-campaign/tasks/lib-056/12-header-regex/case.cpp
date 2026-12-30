#include <regex>
#include <iostream>
int main() {
  std::regex re("a+");
  std::cout << std::regex_match(std::string("aaa"), re) << "\n";
  return std::regex_match(std::string("aaa"), re) ? 0 : 1;
}
