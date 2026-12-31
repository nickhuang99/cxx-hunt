#include <initializer_list>
#include <iterator>
#include <iostream>
int main() {
  std::initializer_list<int> il = {8, 9};
  auto e = std::end(il);
  std::cout << *(e - 1) << " " << (e == il.end()) << "\n";
  return (*(e - 1) == 9 && e == il.end()) ? 0 : 1;
}
