#include <regex>
#include <string>
#include <iostream>
int main() {
  std::string s = "a1b2";
  std::regex re("[0-9]");
  std::sregex_iterator it(s.begin(), s.end(), re), end;
  int n = 0;
  for (; it != end; ++it) n++;
  std::cout << n << "\n";
  return n == 2 ? 0 : 1;
}
