#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3};
  int first = *v.begin();
  v.insert(v.begin(), 0);
  std::cout << first << " " << v[0] << " " << *v.begin() << "\n";
  return (v[0] == 0 && *v.begin() == 0) ? 0 : 1;
}
