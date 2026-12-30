#include <set>
#include <iostream>
int main() {
  std::multiset<int> s;
  auto a = s.emplace(1);
  auto b = s.emplace(1);
  auto c = s.emplace(0);
  bool ok = a != b && *a == 1 && *b == 1 && *c == 0 && s.size() == 3;
  std::cout << s.size() << " " << (a != b) << " " << *c << "\n";
  return ok ? 0 : 1;
}
