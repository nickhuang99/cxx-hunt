#include <string>
#include <iostream>
int main() {
  unsigned long v = std::stoul("0x1F", 0, 16);
  std::cout << v << "\n";
  return v == 31UL ? 0 : 1;
}
