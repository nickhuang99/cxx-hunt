#include <string>
#include <iostream>
// named requirement CharTraits: char_traits<char> members
int main() {
  bool a = std::char_traits<char>::length("abc") == 3;
  bool b = std::char_traits<char>::eq('a', 'a');
  bool c = std::char_traits<char>::lt('a', 'b');
  std::cout << a << b << c << "\n";
  return (a && b && c) ? 0 : 1;
}
