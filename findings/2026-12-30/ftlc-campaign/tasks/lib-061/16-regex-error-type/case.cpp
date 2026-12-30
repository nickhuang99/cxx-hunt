#include <regex>
#include <iostream>
int main() {
  std::regex_error e(std::regex_constants::error_badrepeat);
  std::cout << e.code() << " " << (e.code() == std::regex_constants::error_badrepeat) << "\n";
  return e.code() == std::regex_constants::error_badrepeat ? 0 : 1;
}
