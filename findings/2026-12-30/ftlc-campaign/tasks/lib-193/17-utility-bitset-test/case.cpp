#include <bitset>
#include <functional>
#include <iostream>
#include <string>
int main() {
  std::bitset<8> b(0x5u);
  std::hash<std::bitset<8>> h;
  std::cout << (h(b) == h(b)) << "\n";
  return h(b) == h(b) ? 0 : 1;
}
