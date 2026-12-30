#include <numeric>
#include <vector>
#include <iostream>
int main() {
  std::vector<int> v(5, -1);
  std::iota(v.begin(), v.end(), 10);
  bool ok = (v[0] == 10 && v[4] == 14);
  std::cout << (ok ? "ok " : "bad ") << v[0] << "," << v[4] << "\n";
  return ok ? 0 : 1;
}
