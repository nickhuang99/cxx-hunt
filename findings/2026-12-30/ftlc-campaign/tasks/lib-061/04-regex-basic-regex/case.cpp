#include <regex>
#include <string>
#include <iostream>
int main() {
  std::basic_regex<char> re("[a-z]+");
  std::cout << (re.mark_count() == 0) << " " << re.flags() << "\n";
  return re.mark_count() == 0 ? 0 : 1;
}
