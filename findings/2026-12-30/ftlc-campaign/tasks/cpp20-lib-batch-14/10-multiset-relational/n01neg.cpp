#include <set>
int main() {
  // different comparator type -> different container type, no cross comparison
  std::multiset<int, std::greater<int>> a{1, 1};
  std::multiset<int> b{1, 1};
  bool r = (a == b);
  (void)r;
  return 0;
}
