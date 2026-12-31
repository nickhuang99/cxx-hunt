#include <initializer_list>
#include <iterator>
#include <iostream>
int main() {
  std::initializer_list<int> il = {5, 6, 7};
  auto b = std::begin(il);
  std::cout << *b << " " << (std::end(il) - b) << "\n";
  return (*b == 5 && std::end(il) - b == 3) ? 0 : 1;
}
