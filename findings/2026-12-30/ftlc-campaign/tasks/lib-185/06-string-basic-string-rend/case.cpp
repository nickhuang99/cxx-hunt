#include <string>
#include <iostream>
int main() {
  std::string s("abcd");
  std::string out;
  for (std::string::reverse_iterator i = s.rbegin(); i != s.rend(); ++i) out += *i;
  std::cout << out << "\n";
  return out == "dcba" ? 0 : 1;
}
