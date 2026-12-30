#include <locale>
#include <iostream>
int main() {
  const std::ctype<char>& ct = std::use_facet<std::ctype<char>>(std::locale::classic());
  bool b = ct.is(std::ctype_base::blank, ' ');
  bool nb = ct.is(std::ctype_base::blank, '\n');
  std::cout << b << nb << "\n";
  return (b && !nb) ? 0 : 1;
}
