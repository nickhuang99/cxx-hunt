#include <regex>
#include <iostream>
int main() {
  std::string s = "abc";
  std::regex_constants::match_flag_type f = std::regex_constants::match_default;
  bool m = std::regex_match(s, std::regex("abc"), f);
  std::regex_constants::match_flag_type cont = std::regex_constants::match_continuous;
  bool base = std::regex_search(s, std::regex("bc"), std::regex_constants::match_default);
  bool cont_fail = std::regex_search(s, std::regex("bc"), cont);
  std::cout << m << base << cont_fail << "\n";
  return (m && base && !cont_fail) ? 0 : 1;
}
