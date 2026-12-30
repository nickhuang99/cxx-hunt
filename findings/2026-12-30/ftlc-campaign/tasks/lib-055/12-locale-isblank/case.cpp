#include <locale>
#include <iostream>
int main() {
  std::locale loc = std::locale::classic();
  bool b = std::isblank(' ', loc);
  bool nb = std::isblank('\t', loc);
  std::cout << b << nb << "\n";
  return (b && nb) ? 0 : 1;
}
