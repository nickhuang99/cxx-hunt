#include <map>
#include <iostream>
// named requirement AssociativeContainer: key/value, find, iterate in order
int main() {
  std::map<int, int> m{{3, 1}, {1, 2}, {2, 3}};
  int prev = -1; bool sorted = true;
  for (auto& kv : m) { if (kv.first < prev) sorted = false; prev = kv.first; }
  std::cout << sorted << " " << m[2] << " " << (m.find(4) == m.end()) << "\n";
  return (sorted && m[2] == 3 && m.find(4) == m.end()) ? 0 : 1;
}
