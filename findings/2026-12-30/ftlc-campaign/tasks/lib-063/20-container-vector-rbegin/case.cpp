#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  auto it = v.end();
  bool at_end = (it == v.begin() + 3);
  int last = *(it - 1);
  std::cout << at_end << " " << last << "\n";
  return (at_end && last == 3) ? 0 : 1;
}
