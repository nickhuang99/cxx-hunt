#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  std::vector<int>::reverse_iterator r = v.rend();
  --r;
  std::cout << *r << " " << (r != v.rend()) << "\n";
  return *r == 1 ? 0 : 1;
}
