#include <bitset>
#include <iostream>
int main() {
  std::bitset<8> b(0xAAu);
  std::cout << b.count() << " " << b.size() << " " << b[1] << b[0] << "\n";
  return (b.count() == 4 && b.size() == 8) ? 0 : 1;
}
