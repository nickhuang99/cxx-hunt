#include <regex>
#include <iostream>
int main() {
  std::regex re("a+", std::regex::icase);
  std::regex_constants::syntax_option_type opt = std::regex_constants::ECMAScript;
  bool m = std::regex_match(std::string("AAA"), re);
  std::cout << m << " " << (opt == std::regex_constants::ECMAScript) << "\n";
  return (m && opt == std::regex_constants::ECMAScript) ? 0 : 1;
}
