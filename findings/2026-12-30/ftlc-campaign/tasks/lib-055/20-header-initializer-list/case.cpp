#include <initializer_list>
#include <vector>
#include <iostream>
int main() {
  std::initializer_list<int> il = {1, 2, 3};
  int s = 0; for (int x : il) s += x;
  std::vector<int> v(il);
  std::cout << s << " " << v.size() << "\n";
  return (s == 6 && v.size() == 3) ? 0 : 1;
}
