#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  std::vector<int>::reverse_iterator r = v.rbegin();
  std::cout << *r << " " << *(r + 2) << "\n";
  return (*r == 3 && *(r + 2) == 1) ? 0 : 1;
}
