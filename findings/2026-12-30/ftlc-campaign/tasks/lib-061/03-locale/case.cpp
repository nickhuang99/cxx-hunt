#include <locale>
#include <iostream>
int main() {
  std::locale loc("C");
  std::cout << loc.name() << " " << (loc == std::locale::classic()) << "\n";
  return loc.name() == "C" ? 0 : 1;
}
