#include <climits>
#include <iostream>
int main() {
  std::cout << (CHAR_BIT == 8) << " " << (INT_MAX > 0) << " " << (SCHAR_MIN < 0) << "\n";
  return (CHAR_BIT == 8 && INT_MAX == 2147483647) ? 0 : 1;
}
