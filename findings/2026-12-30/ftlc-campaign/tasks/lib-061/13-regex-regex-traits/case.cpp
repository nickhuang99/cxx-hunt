#include <regex>
#include <string>
#include <iostream>
int main() {
  std::regex re("a+");
  std::regex_traits<char> tr;
  bool ic = tr.isctype('A', std::regex_traits<char>::char_class_type(0));
  (void)ic;
  std::locale l = tr.getloc();
  (void)l;
  std::cout << tr.length("abc") << " " << tr.value('7', 10) << "\n";
  return (tr.length("abc") == 3 && tr.value('7', 10) == 7) ? 0 : 1;
}
