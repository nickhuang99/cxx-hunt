#include <bitset>
#include <iostream>
#include <stdexcept>
int main() {
  std::bitset<8> b(0xFF);
  bool t = b.test(0);
  bool threw = false;
  try { b.test(8); } catch (const std::out_of_range&) { threw = true; }
  std::cout << t << " " << threw << "\n";
  return (t && threw) ? 0 : 1;
}
