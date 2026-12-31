#include <bitset>
#include <iostream>
int main() {
  std::bitset<8> b(0x80u);
  unsigned long long v = b.to_ullong();
  std::cout << v << "\n";
  return v == 128ULL ? 0 : 1;
}
