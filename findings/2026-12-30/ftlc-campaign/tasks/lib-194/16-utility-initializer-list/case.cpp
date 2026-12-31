#include <initializer_list>
#include <iostream>
int sum(std::initializer_list<int> l) { int s = 0; for (int x : l) s += x; return s; }
int main() {
  std::initializer_list<int> il = {1, 2, 3, 4};
  std::cout << sum(il) << " " << il.size() << "\n";
  return (sum(il) == 10 && il.size() == 4) ? 0 : 1;
}
