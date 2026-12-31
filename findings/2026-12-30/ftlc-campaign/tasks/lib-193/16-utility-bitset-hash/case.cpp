#include <bitset>
#include <iostream>
int main() {
  std::bitset<8> all(0xFF);
  std::bitset<8> none(0);
  bool a = all.all() && !all.any() == false;
  bool b = none.none() && !none.any();
  std::cout << a << b << "\n";
  return (a && b) ? 0 : 1;
}
