#include <algorithm>
#include <cstdlib>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v{1, 2, 3, 4, 5};
  std::random_shuffle(v.begin(), v.end());
  std::vector<int> s = v;
  std::sort(s.begin(), s.end());
  bool ok = s == std::vector<int>({1, 2, 3, 4, 5});
  std::cout << ok << " " << v.size() << "\n";
  return (ok && v.size() == 5) ? 0 : 1;
}
