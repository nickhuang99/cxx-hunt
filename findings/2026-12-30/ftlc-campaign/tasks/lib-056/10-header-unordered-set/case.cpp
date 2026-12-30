#include <unordered_set>
#include <iostream>
int main() {
  std::unordered_set<int> s{1, 2, 3};
  s.insert(2);
  s.erase(1);
  std::cout << s.size() << " " << s.count(2) << " " << s.count(1) << "\n";
  return (s.size() == 2 && s.count(2) == 1 && s.count(1) == 0) ? 0 : 1;
}
