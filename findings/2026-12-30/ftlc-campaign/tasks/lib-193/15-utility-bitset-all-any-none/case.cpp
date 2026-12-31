#include <bitset>
#include <iostream>
int main() {
  std::bitset<8> a(0x0Fu);
  std::bitset<8> b(0xF0u);
  std::bitset<8> c = a & b;
  std::bitset<8> d = a | b;
  std::cout << c.count() << " " << d.count() << "\n";
  return (c.count() == 0 && d.count() == 8) ? 0 : 1;
}
