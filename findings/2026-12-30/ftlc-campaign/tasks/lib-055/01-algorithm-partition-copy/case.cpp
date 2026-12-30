#include <algorithm>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> a{1, 2, 3, 4}, t, f;
  std::partition_copy(a.begin(), a.end(), std::back_inserter(t), std::back_inserter(f),
                      [](int x){ return x % 2 == 1; });
  std::cout << t.size() << f.size() << " " << t[0] << t[1] << f[0] << f[1] << "\n";
  return (t.size() == 2 && f.size() == 2 && t[0] == 1 && f[0] == 2) ? 0 : 1;
}
